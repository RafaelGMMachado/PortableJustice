// gs_replay: replays an uncompressed PCSX2 GS dump and writes the picture on screen at the last
// VSync (and, on request, at the start of the dump and at every VSync). Compressed dumps are
// handled by tools/gs_replay.py.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "d3d11_backend.hpp"
#include "gs_core.hpp"

using namespace jlh::gs;

namespace {

// Layout of the state block of version 9, matched against real dumps (see README.md).
constexpr uint32_t kStateVersion = 9;
constexpr size_t kStateVram = 425;
constexpr size_t kStatePaths = kStateVram + kVramSize;
constexpr size_t kStateSize = kStatePaths + 4 * 20 + 4;
constexpr size_t kPrivilegedSize = 8192;

struct Packet {
    uint8_t kind;
    unsigned path = 0;
    size_t offset = 0, size = 0;
};

struct Dump {
    std::vector<uint8_t> file;
    int width = 0, height = 0;
    size_t state = 0, privileged = 0;
    std::vector<Packet> packets;
};

uint32_t load32(const uint8_t* data) {
    uint32_t value;
    std::memcpy(&value, data, 4);
    return value;
}
uint64_t load64(const uint8_t* data) {
    uint64_t value;
    std::memcpy(&value, data, 8);
    return value;
}

Dump readDump(const std::string& path) {
    std::ifstream stream(path, std::ios::binary);
    if (!stream) throw std::runtime_error("não foi possível ler " + path);
    Dump dump;
    dump.file.assign(std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>());
    const std::vector<uint8_t>& file = dump.file;
    size_t at = 0;
    const auto take = [&](size_t size) {
        if (size > file.size() - at) throw std::runtime_error("dump truncado no byte " + std::to_string(at));
        const size_t start = at;
        at += size;
        return start;
    };
    const size_t start = take(8);
    if (load32(&file[start]) != 0xFFFFFFFF) throw std::runtime_error("não é um dump .gs descomprimido do formato atual");
    const uint32_t headerSize = load32(&file[start + 4]);
    if (headerSize < 36) throw std::runtime_error("cabeçalho pequeno demais");
    const size_t header = take(headerSize);
    const uint32_t version = load32(&file[header]), stateSize = load32(&file[header + 4]);
    dump.width = static_cast<int>(load32(&file[header + 20]));
    dump.height = static_cast<int>(load32(&file[header + 24]));
    if (version != kStateVersion || stateSize != kStateSize)
        throw std::runtime_error("estado do GS não suportado: versão " + std::to_string(version) + ", " +
                                 std::to_string(stateSize) + " bytes (esperado versão 9, " +
                                 std::to_string(kStateSize) + ")");
    dump.state = take(stateSize);
    dump.privileged = take(kPrivilegedSize);
    while (at < file.size()) {
        Packet packet;
        packet.kind = file[take(1)];
        if (packet.kind == 0) {
            const size_t info = take(5);
            const uint8_t source = file[info];
            // 1 = PATH2, 2 = PATH3, 3 = PATH1.
            if (source < 1 || source > 3) throw std::runtime_error("path de Transfer não suportado");
            packet.path = source - 1;
            packet.size = load32(&file[info + 1]);
        } else if (packet.kind == 1) {
            packet.size = 1;
        } else if (packet.kind == 2) {
            packet.size = 4;
        } else if (packet.kind == 3) {
            packet.size = kPrivilegedSize;
        } else {
            throw std::runtime_error("id de pacote desconhecido: " + std::to_string(packet.kind));
        }
        packet.offset = take(packet.size);
        dump.packets.push_back(packet);
    }
    return dump;
}

Registers initialRegisters(const uint8_t* state) {
    Registers r;
    r.prim = load64(state + 4) & 0x7FF;
    r.prmodecont = load64(state + 12) & 1;
    r.prmode = load64(state + 4) & 0x7F8;
    r.texclut = load64(state + 20);
    r.scanmsk = load64(state + 28);
    r.texa = load64(state + 36);
    r.fogcol = load64(state + 44);
    r.dimx = load64(state + 52);
    r.dthe = load64(state + 60);
    r.colclamp = load64(state + 68);
    r.pabe = load64(state + 76);
    r.bitbltbuf = load64(state + 84);
    r.trxdir = load64(state + 92) & 3;
    r.trxpos = load64(state + 100);
    r.trxreg = load64(state + 108);
    for (unsigned i = 0; i < 2; ++i) {
        const uint8_t* c = state + 124 + 96 * i;
        ContextRegisters& context = r.context[i];
        uint64_t* fields[] = {&context.xyoffset, &context.tex0, &context.tex1, &context.clamp,
                              &context.miptbp1, &context.miptbp2, &context.scissor, &context.alpha,
                              &context.test, &context.fba, &context.frame, &context.zbuf};
        for (unsigned f = 0; f < 12; ++f) *fields[f] = load64(c + 8 * f);
    }
    return r;
}

Vertex initialVertex(const uint8_t* state) {
    Vertex v;
    for (unsigned i = 0; i < 4; ++i) v.color[i] = state[316 + i];
    std::memcpy(&v.q, state + 320, 4);
    std::memcpy(&v.s, state + 324, 4);
    std::memcpy(&v.t, state + 328, 4);
    v.u = load32(state + 332) & 0x3FFF;
    v.v = (load32(state + 332) >> 16) & 0x3FFF;
    return v;
}

struct Image {
    int width = 0, height = 0;
    std::vector<uint8_t> rgb;
};

struct Display {
    bool enabled = false;
    uint32_t fbp = 0, fbw = 0, psm = 0, x = 0, y = 0;
    int width = 0, height = 0;
    bool frameMode = false;  // SMODE2 INT=1, FFMD=1: each field shows every line of its own buffer
};

int gForcedBase = -1;  // --base: reads this buffer (in words) instead of the one DISPFB names
std::string gLargePath;  // --large: all the pixels of a buffer at the end, 32 bits each
Region gLarge{};
float gHud = 1;  // --hud: Gs::narrowHud
int gWindowWidth = 0, gWindowHeight = 0;  // --window: --large gives what a window of this size shows
bool gWeave = false;   // --weave: weaves the two field buffers (off by default: it worsens 27 of 47 dumps, see GRAPHICS_RESEARCH.md)

// The frame buffer the video output reads, from the privileged registers.
Display display(const uint8_t* privileged, Report& report) {
    const uint64_t pmode = load64(privileged);
    Display d;
    if ((pmode & 3) == 3) report.note("mistura dos dois circuitos de saída (usado só o circuito 2)");
    if (!(pmode & 3)) return d;
    const size_t circuit = (pmode & 2) ? 0x90 : 0x70;
    const uint64_t buffer = load64(privileged + circuit), area = load64(privileged + circuit + 0x10);
    d.enabled = true;
    d.fbp = bits(buffer, 0, 9) * 32;
    if (gForcedBase >= 0) d.fbp = static_cast<uint32_t>(gForcedBase);
    d.fbw = bits(buffer, 9, 6);
    d.psm = bits(buffer, 15, 5);
    d.x = bits(buffer, 32, 11);
    d.y = bits(buffer, 43, 11);
    d.width = static_cast<int>((bits(area, 32, 12) + 1) / (bits(area, 23, 4) + 1));
    d.height = static_cast<int>((bits(area, 44, 11) + 1) / (bits(area, 27, 2) + 1));
    // SMODE2 interlaced in FRAME mode (INT=1, FFMD=1): each field shows every buffer line, so the
    // buffer is half as tall as the DISPLAY rectangle.
    if ((load64(privileged + 0x20) & 3) == 3) {
        d.height = (d.height + 1) / 2;
        d.frameMode = true;
    }
    return d;
}

// The other field's buffer: the first display base, in the dump's register snapshots, that differs from `fbp`
// (the game flips between two buffers, one per field). -1 when there is none or when --base forced a buffer.
int otherBase(const std::vector<const uint8_t*>& snapshots, uint32_t fbp) {
    if (gForcedBase >= 0) return -1;
    Report ignored;
    for (const uint8_t* snapshot : snapshots) {
        const Display d = display(snapshot, ignored);
        if (d.enabled && d.fbp != fbp) return static_cast<int>(d.fbp);
    }
    return -1;
}

// The register snapshots of a dump: the one at its start, then every later one.
std::vector<const uint8_t*> snapshotsOf(const Dump& dump) {
    std::vector<const uint8_t*> list{&dump.file[dump.privileged]};
    for (const Packet& packet : dump.packets)
        if (packet.kind == 3) list.push_back(&dump.file[packet.offset]);
    return list;
}

// Vertical position of the displayed field, in buffer lines (HIPÓTESE medida contra a memória do PCSX2 em 20 dumps,
// ver GRAPHICS_RESEARCH.md): the odd field sits about 0.4 of a buffer line lower than the output grid, the even one
// about 0.05. Only when the picture is stretched: at the buffer's own size it is copied as it is. Stretching puts
// the first and last lines on the first and last output lines.
constexpr float kFieldOffset[2] = {-0.05f, -0.4f};

// Weave of the two field buffers, only with --weave (6th round, ver GRAPHICS_RESEARCH.md 6.5). It helps still pictures
// (menus: +2 to +7 points on the game areas) and hurts moving ones, so it is not the default. HIPÓTESE medida contra
// a captura do PCSX2: the game renders each field into its own buffer, half a line apart, so the full picture has
// the displayed buffer's lines on the lines of its parity (`field`) and the other buffer's on the others. Stretching
// that 2x-tall picture to the output puts its centre half a line up: -0.5 (a plateau from -0.5 to -0.25 in the
// measurements).
constexpr float kWeaveOffset = -0.5f;

// Reads the displayed rectangle and stretches it (bilinear) to the output size, as a TV picture of `field`. With
// `other` (the other field's buffer, in words, or -1) in frame mode, the two buffers are woven first.
Image compose(const Memory& memory, const Display& d, int width, int height, unsigned field, Report& report,
              int other = -1) {
    Image image{width, height, std::vector<uint8_t>(static_cast<size_t>(width) * height * 3, 0)};
    if (!d.enabled || d.width <= 0 || d.height <= 0 || !d.fbw) {
        report.note("saída de vídeo desligada (imagem preta)");
        return image;
    }
    if (d.psm != PSMCT32 && d.psm != PSMCT24 && d.psm != PSMCT16 && d.psm != PSMCT16S) {
        report.note("formato de saída não suportado (imagem preta)");
        return image;
    }
    // Weave only when the picture is stretched (at the buffer's own size it is copied as it is).
    const bool weave = gWeave && other >= 0 && d.frameMode && height != d.height;
    Display view = d;  // what is read: the buffer, or the woven picture twice as tall
    if (weave) view.height = 2 * d.height;
    std::vector<uint32_t> source(static_cast<size_t>(view.width) * view.height);
    const auto fetch = [&](uint32_t base, int x, int y) {
        uint32_t value = memory.read(d.psm, base, d.fbw, d.x + x, d.y + y);
        return psmIs16(d.psm) ? expand16(static_cast<uint16_t>(value), 0) : value;
    };
    for (int y = 0; y < d.height; ++y)
        for (int x = 0; x < d.width; ++x) {
            if (!weave) {
                source[static_cast<size_t>(y) * d.width + x] = fetch(d.fbp, x, y);
            } else {
                source[static_cast<size_t>(2 * y + (field & 1)) * d.width + x] = fetch(d.fbp, x, y);
                source[static_cast<size_t>(2 * y + 1 - (field & 1)) * d.width + x] =
                    fetch(static_cast<uint32_t>(other), x, y);
            }
        }
    const auto position = [](int i, int out, int in, float offset, int& a, int& b) {
        const float step = out > 1 ? static_cast<float>(in - 1) / static_cast<float>(out - 1) : 0.0f;
        const float at = std::clamp(i * step + offset, 0.0f, static_cast<float>(in - 1));
        a = static_cast<int>(at);
        b = std::min(a + 1, in - 1);
        return at - a;
    };
    for (int y = 0; y < height; ++y) {
        int y0, y1;
        const float offset = height == d.height ? 0.0f : weave ? kWeaveOffset : kFieldOffset[field & 1];
        const float wy = position(y, height, view.height, offset, y0, y1);
        for (int x = 0; x < width; ++x) {
            int x0, x1;
            const float wx = position(x, width, d.width, 0.0f, x0, x1);
            for (int c = 0; c < 3; ++c) {
                const auto at = [&](int px, int py) {
                    return static_cast<float>((source[static_cast<size_t>(py) * d.width + px] >> (8 * c)) & 255);
                };
                const float value = (at(x0, y0) * (1 - wx) + at(x1, y0) * wx) * (1 - wy) +
                                    (at(x0, y1) * (1 - wx) + at(x1, y1) * wx) * wy;
                image.rgb[(static_cast<size_t>(y) * width + x) * 3 + c] = static_cast<uint8_t>(value + 0.5f);
            }
        }
    }
    return image;
}

void writeFile(const std::string& path, const std::string& head, const void* data, size_t size) {
    std::ofstream stream(path, std::ios::binary);
    stream << head;
    stream.write(static_cast<const char*>(data), static_cast<std::streamsize>(size));
    if (!stream) throw std::runtime_error("não foi possível gravar " + path);
}

void writePpm(const std::string& path, const Image& image) {
    writeFile(path, "P6\n" + std::to_string(image.width) + " " + std::to_string(image.height) + "\n255\n",
              image.rgb.data(), image.rgb.size());
}

std::string json(const std::map<std::string, uint64_t>& values) {
    std::string out = "{";
    for (const auto& [name, count] : values) {
        if (out.size() > 1) out += ", ";
        out += "\"" + name + "\": " + std::to_string(count);  // names are fixed strings without quotes
    }
    return out + "}";
}

// What was on screen at the start of the dump or at one VSync.
struct Frame {
    Display display;
    Image image;
    double inherited = -1;  // % of pixels that depend on what was rendered before the dump
    unsigned field = 0;     // interlace field shown (the VSync packet's; for the start, the one before the first VSync)
};

std::string frameJson(const Frame& frame) {
    char text[96];
    std::snprintf(text, sizeof text, "{\"base\": %u", frame.display.fbp);
    std::string out = text;
    out += ", \"campo\": " + std::to_string(frame.field);
    if (frame.inherited >= 0) {
        std::snprintf(text, sizeof text, ", \"herdado\": %.3f", frame.inherited);
        out += text;
    }
    return out + "}";
}

std::string reportJson(const Report& r, const Display& d, const Frame& initial, const std::vector<Frame>& frames) {
    char display[160];
    std::snprintf(display, sizeof display,
                  "{\"base\": %u, \"largura_buffer\": %u, \"psm\": %u, \"largura\": %d, \"altura\": %d}", d.fbp,
                  d.fbw * 64, d.psm, d.width, d.height);
    std::string list;
    for (const Frame& frame : frames) list += (list.empty() ? "" : ", ") + frameJson(frame);
    return "{\n  \"quadros\": " + std::to_string(frames.size()) + ",\n  \"saida_de_video\": " + display +
           ",\n  \"quadro_inicial\": " + frameJson(initial) + ",\n  \"quadros_detalhe\": [" + list + "]" +
           ",\n  \"primitivas_recebidas\": " + std::to_string(r.kicked) + ",\n  \"primitivas_desenhadas\": " +
           json(r.drawn) + ",\n  \"primitivas_descartadas\": " + json(r.discarded) +
           ",\n  \"nao_suportado\": " + json(r.unsupported) + ",\n  \"lotes\": " + std::to_string(r.batches) +
           ",\n  \"uploads\": " + std::to_string(r.transfers) + ",\n  \"texturas_decodificadas\": " +
           std::to_string(r.texturesDecoded) + ",\n  \"copias_para_a_memoria\": " + std::to_string(r.writebacks) + ",\n  \"texturas_de_alvo\": " + std::to_string(r.targetTextures) + ",\n  \"texturas_emendadas\": " + std::to_string(r.mendedTextures) +
           ",\n  \"copias_locais\": " + std::to_string(r.localCopies) + ",\n  \"lotes_divididos_por_leitura\": " +
           std::to_string(r.feedbackSplits) + ",\n  \"faixas_em_bloco\": " + std::to_string(r.strips) + "\n}\n";
}

struct Playback {
    std::vector<Frame> frames;  // one per VSync
    Frame last;                 // the output picture: after the last packet
    std::vector<Region> drawn;
};

Playback play(const Dump& dump, Memory& memory, Backend& backend, Report& report, int width, int height) {
    const uint8_t* state = &dump.file[dump.state];
    const std::vector<const uint8_t*> snapshots = snapshotsOf(dump);
    std::vector<uint8_t> privileged(dump.file.begin() + dump.privileged,
                                    dump.file.begin() + dump.privileged + kPrivilegedSize);
    Gs gs(memory, backend, report);
    gs.narrowHud(gHud);
    gs.restore(initialRegisters(state), initialVertex(state));

    Playback result;
    const auto present = [&](unsigned field) {
        gs.sync();
        result.last.field = field;
        result.last.display = display(privileged.data(), report);
        result.last.image = compose(memory, result.last.display, width, height, field, report,
                                    otherBase(snapshots, result.last.display.fbp));
        if (gLargePath.empty()) return;
        const std::vector<uint32_t> pixels = gWindowWidth ? gs.screenshot(gLarge, gWindowWidth, gWindowHeight) : gs.picture(gLarge);
        writeFile(gLargePath, "", pixels.data(), pixels.size() * sizeof pixels[0]);
    };
    bool drawnSinceVsync = false;
    for (const Packet& packet : dump.packets) {
        const uint8_t* data = &dump.file[packet.offset];
        if (packet.kind == 0) {
            gs.transfer(packet.path, data, packet.size);
            drawnSinceVsync = true;
        } else if (packet.kind == 1) {
            present(data[0] & 1);
            drawnSinceVsync = false;
            result.frames.push_back(result.last);
        } else if (packet.kind == 2) {
            report.note("ReadFIFO ignorado");
        } else {
            std::memcpy(privileged.data(), data, kPrivilegedSize);
        }
    }
    if (result.frames.empty() || drawnSinceVsync) present(result.frames.empty() ? 0 : 1 - result.frames.back().field);
    if (gs.pathBusy()) report.note("pacote GIF incompleto no fim do dump");
    result.drawn = gs.drawnRegions();
    return result;
}

// Percentage of pixels that differ between two pictures of the same size.
double differing(const Image& a, const Image& b) {
    size_t count = 0;
    for (size_t i = 0; i < a.rgb.size(); i += 3) count += std::memcmp(&a.rgb[i], &b.rgb[i], 3) != 0;
    return 100.0 * static_cast<double>(count) / static_cast<double>(a.rgb.size() / 3);
}

const char* const kUsage =
    "uso: gs_replay <dump.gs> <saida.ppm> [--report arquivo.json] [--size LxA] [--frames prefixo]\n"
    "                 [--provenance] [--vram arquivo] [--base palavras] [--clear-display] [--weave] [--hardware] [--scale N] [--large arquivo BP,BW,L,A] [--window LxA[,NITIDEZ]] [--hud LARGURA]\n";

int run(int argc, char** argv) {
    std::string input, output, reportPath, framesPrefix, vramPath;
    int width = 0, height = 0;
    int scale = 1;
    float sharpness = 0;
    bool hardware = false, clearDisplay = false, provenance = false;
    for (int i = 1; i < argc; ++i) {
        const std::string argument = argv[i];
        const auto value = [&]() -> std::string {
            if (i + 1 >= argc) throw std::runtime_error("falta o valor de " + argument);
            return argv[++i];
        };
        if (argument == "--report") reportPath = value();
        else if (argument == "--frames") framesPrefix = value();
        else if (argument == "--vram") vramPath = value();
        else if (argument == "--base") gForcedBase = std::stoi(value());
        else if (argument == "--weave") gWeave = true;
        else if (argument == "--hardware") hardware = true;
        else if (argument == "--hud") gHud = std::stof(value());
        else if (argument == "--window") {
            if (std::sscanf(value().c_str(), "%dx%d,%f", &gWindowWidth, &gWindowHeight, &sharpness) < 2) throw std::runtime_error("--window espera LARGURAxALTURA[,NITIDEZ]");
        } else if (argument == "--large") {
            gLargePath = value();
            if (std::sscanf(value().c_str(), "%u,%u,%d,%d", &gLarge.bp, &gLarge.bw, &gLarge.x1, &gLarge.y1) != 4) throw std::runtime_error("--large espera ARQUIVO BP,BW,LARGURA,ALTURA");
        } else if (argument == "--scale") scale = std::atoi(value().c_str());
        else if (argument == "--clear-display") clearDisplay = true;
        else if (argument == "--provenance") provenance = true;
        else if (argument == "--size") {
            if (std::sscanf(value().c_str(), "%dx%d", &width, &height) != 2 || width <= 0 || height <= 0)
                throw std::runtime_error("--size espera LARGURAxALTURA");
        } else if (input.empty()) input = argument;
        else if (output.empty()) output = argument;
        else throw std::runtime_error("argumento inesperado: " + argument);
    }
    if (output.empty()) {
        std::fputs(kUsage, stderr);
        return 2;
    }

    const Dump dump = readDump(input);
    if (!width) {
        width = dump.width;
        height = dump.height;
    }
    if (width <= 0 || height <= 0 || width > 4096 || height > 4096) throw std::runtime_error("tamanho de saída inválido");
    const uint8_t* state = &dump.file[dump.state];

    Report report;
    Memory memory;
    std::memcpy(memory.data(), state + kStateVram, kVramSize);
    for (unsigned path = 0; path < 4; ++path)
        if (load64(state + kStatePaths + 20 * path) & 0x7FFF)
            report.note("pacote GIF em andamento no estado inicial (ignorado)");
    const Registers registers = initialRegisters(state);
    if (registers.trxdir != 3 && registers.trxdir != 0) report.note("transferência pendente no estado inicial");

    const uint8_t* privileged = &dump.file[dump.privileged];
    if (clearDisplay) {
        // Proves the picture comes from the replay: wipe what the last VSync will show.
        const uint8_t* last = privileged;
        for (const Packet& packet : dump.packets)
            if (packet.kind == 3) last = &dump.file[packet.offset];
        Report ignored;
        const Display d = display(last, ignored);
        for (int y = 0; d.enabled && y < d.height; ++y)
            for (int x = 0; x < d.width; ++x) memory.write(d.psm, d.fbp, d.fbw, d.x + x, d.y + y, 0);
    }

    // The picture on screen when the dump starts: nothing has been drawn by us yet.
    Report ignored;
    Frame initial;
    initial.display = display(privileged, ignored);
    // The screenshot is taken before the first VSync of the dump, which shows the other field.
    initial.field = 0;
    for (const Packet& packet : dump.packets)
        if (packet.kind == 1) {
            initial.field = 1 - (dump.file[packet.offset] & 1);
            break;
        }
    initial.image = compose(memory, initial.display, width, height, initial.field, ignored,
                            otherBase(snapshotsOf(dump), initial.display.fbp));

    const auto backend = createD3D11Backend(hardware, scale);
    backend->setSharpness(sharpness);
    Playback result = play(dump, memory, *backend, report, width, height);

    if (provenance) {
        // Replay again with a pattern where the dump's render targets were: the pixels of a frame
        // that change did not come only from what we drew.
        Memory poisoned;
        std::memcpy(poisoned.data(), state + kStateVram, kVramSize);
        for (const Region& r : result.drawn)
            for (int y = r.y0; y < r.y1; ++y)
                for (int x = r.x0; x < r.x1; ++x)
                    poisoned.write(r.psm, r.bp, r.bw, x, y, ((x ^ y) & 1) ? 0xA5C35AE7u : 0x3C96E15Bu);
        const Playback other = play(dump, poisoned, *backend, ignored, width, height);
        for (size_t i = 0; i < result.frames.size(); ++i)
            result.frames[i].inherited = differing(result.frames[i].image, other.frames[i].image);
    }

    if (!framesPrefix.empty()) {
        writePpm(framesPrefix + "inicial.ppm", initial.image);
        for (size_t i = 0; i < result.frames.size(); ++i)
            writePpm(framesPrefix + std::to_string(i) + ".ppm", result.frames[i].image);
    }
    writePpm(output, result.last.image);
    if (!vramPath.empty()) writeFile(vramPath, "", memory.data(), kVramSize);
    const std::string text = reportJson(report, result.last.display, initial, result.frames);
    if (!reportPath.empty()) writeFile(reportPath, "", text.data(), text.size());
    std::fputs(text.c_str(), stdout);
    return 0;
}

}  // namespace

int main(int argc, char** argv) {
    try {
        return run(argc, argv);
    } catch (const std::exception& error) {
        std::fprintf(stderr, "erro: %s\n", error.what());
        return 1;
    }
}
