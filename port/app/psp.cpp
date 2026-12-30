// Os modelos do PSP são tiras de triângulos com até quatro ossos por vértice. Os do PS2 são blocos para a VU1 (programa 0x42): cada vértice vai uma vez,
// com a lista dos lugares da tira em que aparece. Um bloco cabe em metade da memória dela: 129 quadwords e 83 lugares.
#include "ps2_files.hpp"
#include "psp.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

namespace jlh::app {
using namespace ps2;
namespace {

constexpr size_t kQuads = 129, kSceneryQuads = 128, kSlots = 83, kShinySlots = 62;
constexpr uint32_t kSkipped = 1 << 15;  // o lugar não fecha um triângulo

int nearest(double value) { return static_cast<int>(std::nearbyint(value)); }

// --- texturas --------------------------------------------------------------------------------

Size sizeOf(const Bytes& texture) { return {get<uint16_t>(texture, 0), get<uint16_t>(texture, 2)}; }


// 16 cores. No PSP os pontos vêm em blocos de 16x8 bytes e a cor 255 de transparência é opaca; no PS2, em linhas. As imagens dos personagens guardam no PS2 a
// transparência ao contrário (opaca é 0) e misturam a cor com realce. A que vai dentro do cenário (a névoa do minimapa) não: é a metade da do PSP e só
// multiplica a cor, senão o mapa sai opaco.
Bytes texture(const Bytes& in, bool scenery = false) {
    const auto [w, h] = sizeOf(in);
    const size_t colors = get<uint16_t>(in, 8);
    if ((get<uint8_t>(in, 4) & ~0x10) || (get<uint8_t>(in, 5) & 0x7F) != 0x20 || !w || !h) bad("texture in another format");
    const uint64_t widthLog = get<uint8_t>(in, 6), heightLog = get<uint8_t>(in, 7);
    const size_t stride = ((w + 1) / 2 + 15) / 16 * 16, lines = (h + 7) / 8 * 8, pixels = colors + 64;
    if (pixels + stride * lines > in.size()) bad("the texture ends too soon");
    const int rw = (w + 7) / 8 * 8, rh = static_cast<int>(lines), pages = (rw + 127) / 128;
    const uint64_t bw = pages * 2;

    Bytes data;
    gifTag(data, 4, 0, 1);
    gsWrite(data, 0x50, uint64_t{1} << 48), gsWrite(data, 0x51, 0), gsWrite(data, 0x52, 8 | uint64_t{2} << 32), gsWrite(data, 0x53, 0);
    gifTag(data, 4, 2, 0);
    for (int i = 0; i < 16; ++i) {
        for (int c = 0; c < 3; ++c) data.push_back(in[colors + i * 4 + c]);
        const int alpha = in[colors + i * 4 + 3];
        data.push_back(static_cast<uint8_t>(((scenery ? alpha : 255 - alpha) * 128 + 127) / 255));
    }
    gifTag(data, 3, 0, 1);
    gsWrite(data, 0x50, (bw | 0x1400) << 48), gsWrite(data, 0x52, rw | uint64_t(rh) << 32), gsWrite(data, 0x53, 0);
    gifTag(data, rw * rh / 2 / 16, 2, 0);
    for (int y = 0; y < rh; ++y)
        for (int x = 0; x < rw / 2; ++x) data.push_back(in[pixels + (y / 8 * (stride / 16) + x / 16) * 128 + y % 8 * 16 + x % 16]);

    Bytes out;
    for (const int value : {w, h, pages * ((rh + 127) / 128) * 32 + 5, int(data.size() / 16), 0x2010, 0}) put(out, static_cast<uint16_t>(value));
    put(out, static_cast<uint32_t>(bw | 0x14 << 6 | widthLog << 12 | heightLog << 16 | (scenery ? 1 : 7) << 20));
    put<uint32_t>(out, 128);
    out.resize(128);
    append(out, data);
    return out;
}

Bytes sceneryPicture(const Bytes& in) { return texture(in, true); }

// --- modelos ---------------------------------------------------------------------------------


std::array<int8_t, 3> normalized(const std::array<int, 3>& n) {
    const double length = std::sqrt(double(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]));
    std::array<int8_t, 3> out;
    for (int i = 0; i < 3; ++i) out[i] = static_cast<int8_t>(std::clamp(nearest(n[i] * 128 / (length ? length : 1)), -128, 127));
    return out;
}

}  // namespace
Weights ps2::normalized(const Weights& raw) {
    Weights out;
    int total = 0;
    for (const auto& [bone, weight] : raw) {
        const auto same = std::find_if(out.begin(), out.end(), [&](const auto& b) { return b.first == bone; });
        same == out.end() ? void(out.emplace_back(bone, weight)) : void(same->second += weight);
        total += weight;
    }
    for (auto& bone : out) bone.second = nearest(bone.second * 255.0 / total);
    std::stable_sort(out.begin(), out.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
    std::erase_if(out, [](const auto& b) { return !b.second; });
    int sum = 0;
    for (const auto& bone : out) sum += bone.second;
    out[0].second += 255 - sum;
    return out;
}
namespace {

// As tiras de uma parte do modelo: a lista de comandos do PSP. `cape`: a normal do pano é ao contrário.
std::vector<Strip> strips(const Bytes& in, size_t at, Size size, bool cape) {
    size_t vertices = at + get<uint32_t>(in, at), command = at + get<uint32_t>(in, at + 4);
    const size_t end = command + get<uint32_t>(in, at + 8);
    std::map<int, int> bones;  // lugar na lista de matrizes -> osso
    uint32_t format = 0;
    int place = 0;
    std::vector<Strip> out;
    while (command < end) {
        const auto word = get<uint32_t>(in, command);
        const uint32_t value = word & 0xFFFFFF;
        command += 4;
        switch (word >> 24) {
        case 0x00: case 0x0B: return out;
        case 0x12: format = value; break;
        case 0x2A: place = static_cast<int>(value / 12); break;
        case 0x0A:
            if (value >> 16 != 8 || (value & 0xFFFF) % 0x38) bad("unknown bone matrix");
            bones[place] = static_cast<int>((value & 0xFFFF) / 0x38);
            break;
        case 0x04: {
            if ((value >> 16 & 7) != 4 || ((format & 0x3FFF) != 0x322 && (format & 0x3FFF) != 0x122)) bad("mesh in another format");
            const int weights = format & 0x600 ? static_cast<int>(format >> 14 & 7) + 1 : 0;
            const size_t uv = (weights + 1) / 2 * 2;
            Strip strip;
            for (uint32_t i = 0; i < (value & 0xFFFF); ++i, vertices += uv + 14) {
                Weights own;
                for (int j = 0; j < weights; ++j)
                    if (const int weight = get<uint8_t>(in, vertices + j)) {
                        if (!bones.contains(j)) bad("vertex with a bone without a matrix");
                        own.emplace_back(bones[j], weight);
                    }
                if (own.empty()) own.emplace_back(0, 128);
                Slot slot{};
                std::array<int, 3> normal;
                for (int j = 0; j < 3; ++j) {
                    normal[j] = get<int8_t>(in, vertices + uv + 4 + j) * (cape ? -1 : 1);
                    slot.vertex.position[j] = get<int16_t>(in, vertices + uv + 8 + 2 * j);
                }
                slot.vertex.normal = normalized(normal);
                slot.vertex.bones = ps2::normalized(own);
                slot.uv = {static_cast<int16_t>(nearest(get<uint16_t>(in, vertices + uv) * double(size.w) / 2048)), static_cast<int16_t>(nearest(get<uint16_t>(in, vertices + uv + 2) * double(size.h) / 2048))};
                strip.push_back(slot);
            }
            out.push_back(std::move(strip));
            break;
        }
        default: bad("unknown mesh command");
        }
    }
    return out;
}

using Row = std::array<uint8_t, 4>;
std::vector<Row> weightRows(const std::vector<const Vertex*>& vertices) {
    const auto entry = [](const Weights& from, size_t i) { return i < from.size() ? std::pair(uint8_t(from[i].first * 4), uint8_t(from[i].second)) : std::pair(uint8_t{255}, uint8_t{255}); };
    std::vector<Row> out;
    for (size_t i = 0; i < vertices.size();) {
        const Weights& bones = vertices[i]->bones;
        if (bones.size() == 1) {  // vários seguidos com o mesmo osso: uma linha só
            size_t last = i;
            while (last < vertices.size() && vertices[last]->bones == bones && last - i < 254) ++last;
            out.push_back({uint8_t(bones[0].first * 4), 255, 255, uint8_t(last - i)});
            i = last;
            continue;
        }
        if (bones.size() > 4) bad("vertex with more than four bones");
        for (size_t j = 0; j < bones.size(); j += 2) {
            const auto [a, x] = entry(bones, j);
            const auto [b, y] = entry(bones, j + 1);
            out.push_back({a, x, b, y});
        }
        ++i;
    }
    if (vertices.back()->bones.size() == 1) out.back()[3] = 255;
    else out.push_back({0, 255, 255, 255});
    return out;
}

struct Copy { size_t from, to, vertex; };  // o lugar `to` repete o vértice que está em `from`
struct Plan {
    std::vector<const Vertex*> vertices;  // os mais repetidos primeiro
    std::vector<std::vector<size_t>> slots;
    std::map<size_t, Copy> rows;          // cópias que vão junto com os vértices, por linha
    std::vector<Copy> rest;               // e as que vão depois
};

Plan plan(const Strip& strip) {
    std::map<Vertex, size_t> seen;
    std::vector<std::pair<const Vertex*, std::vector<size_t>>> found;
    for (size_t i = 0; i < strip.size(); ++i) {
        const auto [at, added] = seen.emplace(strip[i].vertex, found.size());
        if (added) found.emplace_back(&strip[i].vertex, std::vector<size_t>());
        found[at->second].second.push_back(i);
    }
    std::stable_sort(found.begin(), found.end(), [](const auto& a, const auto& b) { return a.second.size() > b.second.size(); });
    Plan out;
    size_t row = 3;
    bool full = false;
    for (size_t i = 0; i < found.size(); ++i) {
        out.vertices.push_back(found[i].first);
        out.slots.push_back(found[i].second);
        for (size_t j = 1; j < found[i].second.size(); ++j) {
            const Copy copy{found[i].second[0], found[i].second[j], i};
            row = std::max(row, i + 3);  // a cópia só pode vir depois do vértice
            if ((full = full || row > found.size() + 1)) out.rest.push_back(copy);
            else out.rows.emplace(row++, copy);
        }
    }
    return out;
}

struct Kind { bool scenery = false, shiny = false, holes = false; };  // as peças do cenário não têm ossos; o que tem brilho é desenhado duas vezes, a segunda com o reflexo

bool fits(const Strip& strip, Kind kind) {
    const bool scenery = kind.scenery;
    if (strip.size() > (kind.shiny ? kShinySlots : kSlots)) return false;
    const Plan p = plan(strip);
    const size_t weights = scenery ? 0 : weightRows(p.vertices).size();
    return 3 * p.vertices.size() + 2 + weights + 1 + (p.rest.size() + 1) / 2 + (kind.shiny ? 2 : 1) <= (scenery ? kSceneryQuads : kQuads);
}

void unpack(Bytes& to, uint32_t kind, size_t count, size_t address, uint32_t flags, const Bytes& data) {
    put(to, static_cast<uint32_t>(kind << 24 | count << 16 | flags | address));
    append(to, data);
    align(to, 4);
}

Bytes block(const Strip& strip, Kind kind) {
    const auto [scenery, shiny, holes] = kind;
    const Plan p = plan(strip);
    const size_t n = p.vertices.size();
    const auto place = [&](size_t slot) { return static_cast<uint16_t>(shiny ? 4 * slot + 1 : 3 * slot); };  // o ponto do reflexo ocupa mais um lugar
    const auto marked = [&](size_t slot) { return static_cast<uint16_t>(place(slot) | (strip[slot].skipped ? kSkipped : 0)); };
    const auto words = [](Bytes& to, std::initializer_list<uint16_t> values) { for (const uint16_t value : values) put(to, value); };

    Bytes positions, normals, indices, weights, copies, coordinates;
    for (const Vertex* v : p.vertices) {
        for (const int16_t x : v->position) put(positions, x);
        for (const int8_t x : v->normal) put(normals, x);
    }
    const size_t first = p.slots[0][0], other = first ? 0 : 1;
    for (int i = 0; i < 2; ++i) words(indices, {place(other), 0, place(other)});
    for (size_t row = 2; row < n + 2; ++row) {
        const size_t own = p.slots[row - 2][0];
        const auto copy = p.rows.find(row);
        if (copy == p.rows.end()) words(indices, {marked(own), place(first), marked(first)});
        else words(indices, {marked(own), place(copy->second.from), marked(copy->second.to)});
    }
    const std::vector<Row> rows = scenery ? std::vector<Row>() : weightRows(p.vertices);
    for (const Row& row : rows) weights.insert(weights.end(), row.begin(), row.end());
    std::vector<Copy> rest = p.rest;
    if (rest.size() % 2) rest.push_back({first, first, 0});
    words(copies, {static_cast<uint16_t>(rest.size() / 2), 0, 0, 0});
    for (const Copy& copy : rest) words(copies, {place(copy.from), marked(copy.to)});
    for (const Slot& slot : strip) put(coordinates, slot.uv[0]), put(coordinates, slot.uv[1]);

    Bytes out;
    put(out, static_cast<uint32_t>(0x04000000 | n));
    if (scenery) put(out, 0x05000001u);  // as posições somam o lugar da peça
    unpack(out, 0x69, n, 0, 0x8000, positions);
    if (scenery) put(out, 0x05000000u);
    unpack(out, 0x6A, n, n, 0x8000, normals);
    unpack(out, 0x69, n + 2, 2 * n, 0xC000, indices);
    size_t quad = 3 * n + 2;
    if (!rows.empty()) unpack(out, 0x6E, rows.size(), quad, 0xC000, weights);
    quad += rows.size();
    unpack(out, 0x6D, 1 + rest.size() / 2, quad, 0xC000, copies);
    quad += 1 + rest.size() / 2;
    Bytes tag;
    const uint32_t loops = uint32_t(0x8000 | strip.size());
    if (shiny) for (const uint32_t word : {loops, 0x40AE4000u, 0x41F3u, 0u, loops, 0x41AE4000u, 0x413Fu, 0u}) put(tag, word);
    else for (const uint32_t word : {loops, holes ? 0x308E4000u : 0x30AE4000u, 0x413u, 0u}) put(tag, word);
    unpack(out, 0x6C, tag.size() / 16, quad, 0xC000, tag);
    // As coordenadas vão para a outra metade da memória da VU1. No cenário, iniciar o programa da peça já troca de metade; num personagem, o programa 28, vazio, troca
    // antes e destroca depois. É o que os arquivos do PS2 fazem, e rodar o 28 à toa custava o dobro de processador numa cidade.
    if (scenery) put(out, 0x14000046u + (shiny ? 2 : 0));
    else put(out, 0x1400001Cu);
    put(out, shiny ? 0x01000104u : 0x01000103u);
    unpack(out, 0x65, strip.size(), 0x81, 0xC000, coordinates);
    put(out, 0x01000101u);
    if (!scenery) put(out, 0x1400001Cu), put(out, 0x14000042u + (shiny ? 2 : 0));
    align(out, 16);
    return out;
}

// Junta as tiras em blocos. `apart`: um bloco por tira; o jogo regrava o pano da capa a cada quadro contando com isso.
Bytes blocks(const std::vector<Strip>& all, bool apart, Kind kind = {}) {
    Strip now;
    Bytes out;
    const auto close = [&] {
        if (!now.empty()) append(out, block(now, kind));
        now.clear();
    };
    for (const Strip& strip : all) {
        if (apart) close();
        bool open = false;
        for (size_t i = 2; i < strip.size(); ++i) {
            Slot a = strip[i - 2], b = strip[i - 1], c = strip[i];
            const auto &pa = a.vertex.position, &pb = b.vertex.position, &pc = c.vertex.position;
            if (pa == pb || pb == pc || pa == pc) {
                open = false;
                continue;
            }
            a.skipped = b.skipped = true, c.skipped = false;
            Strip next = now;
            if (!open) next.push_back(a), next.push_back(b);
            next.push_back(c);
            if (!fits(next, kind)) close(), next = {a, b, c};
            now = std::move(next);
            open = true;
        }
    }
    close();
    return out;
}

Bytes header(const Bytes& in, size_t end) {
    if (end > in.size() || end < 0x68) bad("unknown model header");
    Bytes out(in.begin(), in.begin() + end);
    std::memcpy(&out[8], "PS2", 4);
    std::memset(&out[0x30], 0, 4);
    const size_t at = get<uint16_t>(in, 0x60) * size_t{16}, parts = get<uint16_t>(in, 0x30) * size_t{16};
    const uint32_t count = at && at + 4 <= end ? get<uint32_t>(in, at) : 0;
    if (count && count < 4096 && at + 4 + 10 * count <= end) {
        if (parts && (get<uint8_t>(in, parts) != 1 || get<uint8_t>(in, parts + 1) != 255)) bad("shadow in parts");
        out.resize(at);
        putShadow(out, {{-1, balls(in, at + 4, count)}});
    }
    return out;
}

Bytes model(const Bytes& in, Size size, bool cape) {
    return ps2::model(header(in, get<uint32_t>(in, 0x68)), [&](size_t part) { return strips(in, get<uint32_t>(in, 0x68 + 4 * part), size, cape); }, [&](size_t) { return (get<uint8_t>(in, 0x48) & 0x10) != 0; }, cape);
}

}  // namespace

std::vector<Ball> ps2::balls(const Bytes& in, size_t at, size_t count) {
    std::vector<Ball> out;
    for (size_t i = 0; i < count; ++i, at += 10) out.push_back({{get<int16_t>(in, at), get<int16_t>(in, at + 2), get<int16_t>(in, at + 4)}, get<int16_t>(in, at + 6), get<int16_t>(in, at + 8)});
    return out;
}

// No PS2 as esferas vão em pacotes de 45, que se alternam em dois lugares da VU1. Cada grupo diz em que lugar começa e em que lugar acaba.
void ps2::putShadow(Bytes& out, const Shadow& groups) {
    for (const size_t field : {0x5A, 0x5C, 0x5E, 0x62})
        if (get<uint16_t>(out, field) * size_t{16} > out.size()) bad("table after the shadow");
    align(out, 16);
    set(out, 0x60, static_cast<uint16_t>(out.size() / 16));
    Bytes data, parts;
    uint32_t total = 0, turn = 0;
    put(parts, static_cast<uint8_t>(groups.size()));
    for (const auto& [part, all] : groups) {
        const uint32_t packs = static_cast<uint32_t>(all.size() + 44) / 45, first = turn, last = turn + packs - 1;
        put<uint32_t>(data, 0);
        for (uint32_t pack = 0; pack < packs; ++pack, ++turn) {
            const uint32_t own = std::min<uint32_t>(45, static_cast<uint32_t>(all.size()) - pack * 45);
            put(data, 0x6D000000 | (own + 1) << 16 | (turn & 1 ? 0x300 : 0x200));
            for (const uint32_t word : {own, last & 1, first & 1, 0u}) put(data, static_cast<uint16_t>(word));
            for (uint32_t i = 0; i < own; ++i) {
                const Ball& ball = all[pack * 45 + i];
                for (const int16_t x : ball.position) put(data, x);
                put(data, static_cast<uint8_t>(ball.bone)), put(data, static_cast<uint8_t>(ball.radius));
            }
            put<uint32_t>(data, 0x14000030);
        }
        align(data, 16);
        total += static_cast<uint32_t>(all.size());
        put(parts, static_cast<int8_t>(part)), put<uint8_t>(parts, 0), put(parts, static_cast<uint16_t>(data.size() / 8));  // onde o grupo acaba
    }
    for (const uint32_t word : {uint32_t(data.size() / 16), total, 0u, 0u}) put(out, word);
    append(out, data);
    if (groups.size() == 1 && groups[0].first == -1) return;  // uma sombra só, que vale sempre
    set(out, 0x30, static_cast<uint16_t>(out.size() / 16));
    append(out, parts);
}

Bytes ps2::model(Bytes out, const std::function<std::vector<Strip>(size_t part)>& strips, const std::function<bool(size_t part)>& shines, bool cape) {
    const size_t count = (get<int8_t>(out, 0x4A) + 1) * std::max<size_t>(1, get<int8_t>(out, 0x64));
    if (!count || count > 256) bad("unknown model header");
    align(out, 128);
    for (size_t i = 0; i < count; ++i) {
        set(out, 0x68 + 4 * i, static_cast<uint32_t>(out.size()));  // o último é só o fim
        if (i + 1 == count) break;
        append(out, blocks(strips(i), cape, {false, shines(i)}));
        align(out, 128);
    }
    return out;
}

Files ps2::unpackLump(const Bytes& lump) {
    const auto count = get<uint32_t>(lump, 0);
    if (!count || count > 4096) bad("unknown package");
    Files files;
    for (uint32_t i = 0; i < count; ++i) {
        const auto name = get<uint32_t>(lump, 4 + 12 * i), at = get<uint32_t>(lump, 8 + 12 * i), size = get<uint32_t>(lump, 12 + 12 * i);
        const auto end = name < lump.size() ? std::find(lump.begin() + name, lump.end(), 0) : lump.end();
        if (end == lump.end() || at > lump.size() || size > lump.size() - at) bad("the package ends too soon");
        files.emplace_back(std::string(lump.begin() + name, end), Bytes(lump.begin() + at, lump.begin() + at + size));
    }
    return files;
}

Bytes ps2::packLump(const Files& files) {
    size_t text = 16 + 12 * files.size(), at = text;
    for (const auto& file : files) at += file.first.size() + 1;
    at = (at + 127) / 128 * 128;
    Bytes out, names;
    put(out, static_cast<uint32_t>(files.size()));
    for (size_t i = 0; i < files.size(); ++i) {
        for (const size_t value : {text + names.size(), at, files[i].second.size()}) put(out, static_cast<uint32_t>(value));
        names.insert(names.end(), files[i].first.begin(), files[i].first.end()), names.push_back(0);
        at += (files[i].second.size() + 127) / 128 * 128;
    }
    out.resize(text);
    append(out, names);
    for (const auto& file : files) align(out, 128), append(out, file.second);
    align(out, 128);
    return out;
}

// --- fases -----------------------------------------------------------------------------------

namespace {

// As texturas da fase (NOME.TEX) têm os mesmos blocos comprimidos nas duas versões. Mudam o registro de cada imagem e a paleta: a ordem das cores e a
// transparência, que vai até 128. Guarda o tamanho das imagens, para as malhas.
constexpr size_t kRecord = 64;

uint16_t videoBlocks(const Bytes& in, size_t cell, size_t list, int pages) {
    static constexpr int kOrder[4][8] = {{0, 1, 4, 5, 16, 17, 20, 21}, {2, 3, 6, 7, 18, 19, 22, 23}, {8, 9, 12, 13, 24, 25, 28, 29}, {10, 11, 14, 15, 26, 27, 30, 31}};
    int last = 0;
    for (size_t at = cell + list + 4; get<uint8_t>(in, at) != 0xFF;) {
        const int left = get<uint8_t>(in, at), top = get<uint8_t>(in, at + 1), right = get<uint8_t>(in, at + 2), bottom = get<uint8_t>(in, at + 3);
        if (left > right || top > bottom || right >= 8 * pages) bad("unknown texture rectangle");
        for (int y = top; y <= bottom; ++y)
            for (int x = left; x <= right; ++x) last = std::max(last, (y / 4 * pages + x / 8) * 32 + kOrder[y % 4][x % 8]);
        at += 4 + 4 * size_t(right - left + 1) * size_t(bottom - top + 1);
    }
    return static_cast<uint16_t>(last + 5);  // e quatro da paleta
}

}  // namespace

Bytes ps2::levelTextures(const Bytes& in, Images& images, uint8_t (*alpha)(uint8_t)) {
    Bytes out = in;
    for (size_t entry = 4; get<uint32_t>(in, entry) != 0xFFFFFFFE; entry += 12) {
        const auto number = get<uint32_t>(in, entry), cell = get<uint32_t>(in, entry + 4), count = get<uint32_t>(in, cell);
        if (!get<uint32_t>(in, entry + 8)) continue;
        if (count > 4096) bad("unknown texture cell");
        std::set<size_t> palettes;
        for (uint32_t i = 0; i < count; ++i) {
            const size_t at = cell + kRecord * (i + 1);
            const auto w = get<uint16_t>(in, at), h = get<uint16_t>(in, at + 2);
            const auto list = get<uint32_t>(in, at + 8);
            const int pages = (w + 127) / 128;
            if (get<uint16_t>(in, at + 4) != 0x10C || !w || !h) bad("level image in another format");
            images[number].push_back({w, h});
            std::fill_n(out.begin() + at, kRecord, uint8_t{0});
            set(out, at, w), set(out, at + 2, h), set(out, at + 4, videoBlocks(in, cell, list, pages));
            set<uint16_t>(out, at + 8, 0x10C), set<uint32_t>(out, at + 12, 0x1AA4C0 | 2 * pages), set(out, at + 16, list);
            palettes.insert(cell + get<uint32_t>(in, cell + list));
        }
        for (const size_t palette : palettes)
            for (size_t i = 0; i < 256; ++i) {
                const size_t to = palette + 4 * ((i & ~size_t{24}) | (i & 8) << 1 | (i & 16) >> 1);
                for (size_t c = 0; c < 3; ++c) set(out, to + c, get<uint8_t>(in, palette + 4 * i + c));
                set(out, to + 3, alpha(get<uint8_t>(in, palette + 4 * i + 3)));
            }
    }
    return out;
}

namespace {

// Nas peças comuns, a transparência da textura escurece a cor; nas que têm grades, folhas ou cercas, os pontos transparentes não são desenhados, e aparece o que está
// atrás. O PS2 usa esse modo só nos triângulos com furos; aqui ele vale para a peça toda, e dá no mesmo: nos outros triângulos dela, a transparência é sempre zero.
bool hasHoles(uint32_t flags) { return (flags & 0x410) == 0x400; }

// O começo da lista de uma malha: como as cores se misturam (ALPHA_1, TEST_1 e, nas peças com brilho, ALPHA_2).
Bytes sceneryStart(uint32_t flags) {
    Bytes out(12), registers;
    const bool holes = hasHoles(flags);
    if (flags & 0x10) gsWrite(registers, 0x43, 0x2A), gsWrite(registers, 0x42, 9);
    else gsWrite(registers, 0x42, flags & 0x200 || holes ? 1 : 2);
    gsWrite(registers, 0x47, holes ? 0x582F5 : 0x587F4);
    put(out, static_cast<uint32_t>(0x50000001 + registers.size() / 16));
    put(out, uint64_t{0x1000000000008000} | registers.size() / 16), put<uint64_t>(out, 0xE);
    append(out, registers);
    return out;
}

// O cenário (.world): só as malhas mudam. O resto fica como está, no lugar novo, e cada endereço do arquivo é acertado; são os que o jogo acerta na carga
// (FUN_001b43b8).
// O PSP guarda os cantos das malhas sem a parte quebrada: onde o PS2 tem 240, ele pode ter 239, e entre duas peças vizinhas aparece um risco do fundo.
// Cada coordenada é a do PSP ou uma unidade mais longe do zero. Dois cantos de peças diferentes a até duas unidades um do outro são o mesmo canto, e cada
// par assim diz, eixo por eixo, quais das duas coordenadas crescem; as regras de mais pares valem primeiro. O que nenhuma regra decide fica como está.
using Point = std::array<int16_t, 3>;
struct Placed {
    uint32_t mesh;
    std::array<int, 3> at;
    int turn;  // 1 e 2: x e y ao contrário; 4: depois, um no lugar do outro
};

std::map<uint32_t, std::map<Point, Point>> joined(const std::map<uint32_t, std::map<Point, Point>>& meshes, const std::vector<Placed>& pieces) {
    struct Corner { std::array<int, 3> at, node, out; };
    struct Shape { std::vector<Corner> corners; std::array<int, 3> low, high; };  // uma malha num giro, com os cantos em ordem de x
    struct Turned { int shape; std::array<int, 3> at; };
    constexpr int kReach = 2;
    std::map<uint32_t, int> first;
    int nodes = 0;
    for (const auto& [mesh, points] : meshes) first[mesh] = nodes, nodes += 3 * static_cast<int>(points.size());

    std::map<std::pair<uint32_t, int>, int> known;
    std::vector<Shape> shapes;
    std::vector<Turned> turned;
    for (const Placed& piece : pieces) {
        const std::array<int, 3> from = piece.turn & 4 ? std::array{1, 0, 2} : std::array{0, 1, 2};
        const auto signOf = [&](int axis) { return axis < 2 && piece.turn >> axis & 1 ? -1 : 1; };
        const auto [entry, fresh] = known.try_emplace({piece.mesh, piece.turn}, static_cast<int>(shapes.size()));
        if (fresh) {
            Shape& shape = shapes.emplace_back();
            int node = first.at(piece.mesh);
            for (const auto& [point, same] : meshes.at(piece.mesh)) {
                Corner& corner = shape.corners.emplace_back();
                for (int k = 0; k < 3; ++k) {
                    const int axis = from[k], sign = signOf(axis);
                    corner.at[k] = sign * point[axis], corner.node[k] = node + axis;
                    corner.out[k] = sign * ((point[axis] > 0) - (point[axis] < 0));
                }
                node += 3;
            }
            std::sort(shape.corners.begin(), shape.corners.end(), [](const Corner& a, const Corner& b) { return a.at < b.at; });
            shape.low = shape.high = shape.corners.at(0).at;
            for (const Corner& corner : shape.corners)
                for (int k = 0; k < 3; ++k) shape.low[k] = std::min(shape.low[k], corner.at[k]), shape.high[k] = std::max(shape.high[k], corner.at[k]);
        }
        Turned& out = turned.emplace_back(Turned{entry->second, {}});
        for (int k = 0; k < 3; ++k) {
            if (std::abs(int64_t{piece.at[k]}) > 1 << 24) bad("scenery piece outside the map");
            out.at[k] = signOf(from[k]) * piece.at[from[k]];
        }
    }
    // O cenário repete as peças lado a lado: cada par de malhas na mesma posição, uma da outra, só é comparado uma vez.
    std::map<std::array<int, 5>, int> beside;  // as duas formas e a distância -> pares
    for (size_t i = 0; i < turned.size(); ++i)
        for (size_t j = i + 1; j < turned.size(); ++j) {
            const bool swap = turned[j].shape < turned[i].shape;
            const Turned &a = turned[swap ? j : i], &b = turned[swap ? i : j];
            const Shape &one = shapes[a.shape], &two = shapes[b.shape];
            bool near = true;
            for (int k = 0; k < 3 && near; ++k)
                near = b.at[k] + two.low[k] <= a.at[k] + one.high[k] + kReach && a.at[k] + one.low[k] <= b.at[k] + two.high[k] + kReach;
            if (near) ++beside[{a.shape, b.shape, b.at[0] - a.at[0], b.at[1] - a.at[1], b.at[2] - a.at[2]}];
        }

    std::unordered_map<uint64_t, int> rules;  // os dois nós e o que pode crescer (bit 0 nenhum, 1 só o segundo, 2 só o primeiro, 3 os dois) -> pares
    const auto compare = [&](const Corner& a, const Corner& b, const std::array<int, 3>& away, int pairs) {
        std::array<unsigned, 3> can{};
        for (int k = 0; k < 3; ++k) {
            const int apart = b.at[k] + away[k] - a.at[k];
            if (std::abs(apart) > kReach) return;
            for (int one = 0; one <= (a.out[k] != 0); ++one)
                for (int two = 0; two <= (b.out[k] != 0); ++two)
                    if (a.out[k] * one == apart + b.out[k] * two) can[k] |= 1u << (2 * one + two);
            if (!can[k]) return;
        }
        for (int k = 0; k < 3; ++k) {
            const bool other = a.node[k] > b.node[k];
            const unsigned kind = other ? (can[k] & 9) | (can[k] & 2) << 1 | (can[k] & 4) >> 1 : can[k];
            rules[uint64_t(std::min(a.node[k], b.node[k])) << 34 | uint64_t(std::max(a.node[k], b.node[k])) << 4 | kind] += pairs;
        }
    };
    for (const auto& [pair, pairs] : beside) {
        const auto &one = shapes[pair[0]].corners, &two = shapes[pair[1]].corners;
        const std::array<int, 3> away{pair[2], pair[3], pair[4]};
        size_t start = 0;
        for (const Corner& a : one) {
            while (start < two.size() && two[start].at[0] + away[0] < a.at[0] - kReach) ++start;
            for (size_t i = start; i < two.size() && two[i].at[0] + away[0] <= a.at[0] + kReach; ++i) compare(a, two[i], away, pairs);
        }
    }

    // Grupos de coordenadas que crescem juntas ou ao contrário umas das outras; o último nó é o que não cresce.
    std::vector<int> parent(nodes + 1);
    std::vector<uint8_t> against(nodes + 1);
    for (int i = 0; i <= nodes; ++i) parent[i] = i;
    const auto root = [&](int node) {
        int top = node;
        uint8_t sum = 0;
        for (; parent[top] != top; top = parent[top]) sum ^= against[top];
        while (parent[node] != top && node != top) {
            const int next = parent[node];
            const uint8_t rest = sum ^ against[node];
            parent[node] = top, against[node] = sum;
            node = next, sum = rest;
        }
        return top;
    };
    const auto join = [&](int a, int b, bool other) {
        const int one = root(a), two = root(b);
        if (one != two) parent[one] = two, against[one] = against[a] * (a != one) ^ against[b] * (b != two) ^ other;
    };
    std::vector<std::pair<int, uint64_t>> order;
    for (const auto& [rule, pairs] : rules) order.emplace_back(-pairs, rule);
    std::sort(order.begin(), order.end());
    for (const auto& [pairs, rule] : order) {
        const int a = static_cast<int>(rule >> 34), b = static_cast<int>(rule >> 4 & 0x3FFFFFFF);
        const unsigned kind = rule & 15;
        if (kind & (kind - 1)) join(a, b, kind == 6);  // 9: os dois ou nenhum; 6: um dos dois
        else join(a, nodes, kind >= 4), join(b, nodes, kind == 2 || kind == 8);
    }
    const int still = root(nodes);
    std::vector<int> members(nodes + 1), growing(nodes + 1);
    for (int i = 0; i < nodes; ++i) {
        const int top = root(i);
        ++members[top], growing[top] += i != top && against[i];
    }
    std::map<uint32_t, std::map<Point, Point>> out = meshes;
    int node = 0;
    for (auto& [mesh, points] : out)
        for (auto& [point, to] : points)
            for (int axis = 0; axis < 3; ++axis, ++node) {
                const int top = root(node);
                const bool turned = node != top && against[node], most = growing[top] * 2 > members[top];
                const bool grows = top == still ? turned != (nodes != still && against[nodes]) : turned != most;
                if (grows) to[axis] = static_cast<int16_t>(to[axis] + (to[axis] > 0) - (to[axis] < 0));
            }
    return out;
}

}  // namespace

Bytes ps2::world(const Bytes& in, const Images& images, const Shapes& shapes) {
    constexpr size_t kPieceSize = 60, kFrameSize = 36;
    constexpr uint32_t kNoMesh = 0xC880;  // água, modelo com nome, animação e luz
    const auto field = [&](size_t at) { return get<uint32_t>(in, at); };
    const size_t pieces = field(0x24), pieceCount = field(0), frames = field(0x20), frameCount = field(0x1C);
    if (pieceCount > 65536 || frameCount > 65536) bad("unknown scenery");

    struct Mesh { uint32_t flags; std::vector<Size> sizes; std::vector<uint32_t> places; };  // um lugar por tamanho de imagem
    std::map<uint32_t, Mesh> meshes;
    const auto sizeOfPiece = [&](size_t at) {
        const auto cell = images.find(get<uint16_t>(in, at + 0x34));
        const size_t image = field(at + 0x20) / kRecord - 1;
        return cell != images.end() && image < cell->second.size() ? cell->second[image] : Size{64, 64};
    };
    const auto isMesh = [&](size_t at) { return field(at + 4) && !(field(at + 0x24) & kNoMesh); };
    for (size_t i = 0; i < pieceCount; ++i) {
        const size_t at = pieces + kPieceSize * i;
        if (!isMesh(at)) continue;
        const Size size = sizeOfPiece(at);
        Mesh& mesh = meshes.try_emplace(field(at), Mesh{field(at + 0x24), {}, {}}).first->second;
        if (std::none_of(mesh.sizes.begin(), mesh.sizes.end(), [&](Size s) { return s.w == size.w && s.h == size.h; })) mesh.sizes.push_back(size);
    }

    std::map<uint32_t, std::map<Point, Point>> corners;  // de cada malha: o canto do PSP e o que ele vira
    for (const auto& [start, mesh] : meshes)
        for (const Strip& strip : shapes.strips(start, mesh.sizes[0]))
            for (const Slot& slot : strip) corners[start].emplace(slot.vertex.position, slot.vertex.position);
    std::vector<Placed> placed;
    for (size_t i = 0; i < pieceCount; ++i)
        if (const size_t at = pieces + kPieceSize * i; isMesh(at) && corners.contains(field(at)))
            placed.push_back({field(at), {get<int32_t>(in, at + 0x28), get<int32_t>(in, at + 0x2C), get<int32_t>(in, at + 0x30)}, get<uint16_t>(in, at + 0x36) & 7});
    if (shapes.rough) corners = joined(corners, placed);

    Bytes out;
    struct Moved { size_t from, to, size; };
    std::vector<Moved> moved;  // cada pedaço que ficou igual, e para onde foi
    size_t done = 0;
    std::map<std::pair<uint32_t, size_t>, uint32_t> quads;
    bool list = false;  // o último pedaço tirado foi uma lista, sem nada no lugar
    const auto level = [&] {  // o que vem depois continua alinhado
        size_t to = out.size() / 128 * 128 + done % 128;
        if (to < out.size()) to += 128;
        out.resize(to);
    };
    const auto keep = [&](size_t end) {
        if (end < done || end > in.size()) bad("scenery meshes on top of each other");
        if (list && end > done) level();
        moved.push_back({done, out.size(), end - done});
        out.insert(out.end(), in.begin() + done, in.begin() + end);
        done = end;
    };
    struct Gone { size_t start, end; bool shape; };  // o que sai do arquivo; as malhas novas entram no lugar do primeiro pedaço de cada uma
    std::vector<Gone> gone;
    for (const auto& [start, mesh] : meshes)
        for (const auto& [from, to] : shapes.places(start)) gone.push_back({from, to, from == start});
    std::sort(gone.begin(), gone.end(), [](const Gone& a, const Gone& b) { return a.start < b.start; });
    for (const Gone& part : gone) {
        if (list && part.start >= done && part.start - done < 16) done = part.start;  // só o alinhamento entre duas listas
        keep(part.start);
        done = part.end;
        if ((list = !part.shape)) continue;
        const auto start = static_cast<uint32_t>(part.start);
        Mesh& mesh = meshes.at(start);
        align(out, 16);
        for (size_t i = 0; i < mesh.sizes.size(); ++i) {
            const size_t to = out.size();
            mesh.places.push_back(static_cast<uint32_t>(to));
            append(out, sceneryStart(mesh.flags));
            std::vector<Strip> shape = shapes.strips(start, mesh.sizes[i]);
            for (Strip& strip : shape)
                for (Slot& slot : strip) slot.vertex.position = corners.at(start).at(slot.vertex.position);
            append(out, blocks(shape, false, {true, (mesh.flags & 0x10) != 0, hasHoles(mesh.flags)}));
            align(out, 16);
            quads[{start, i}] = static_cast<uint32_t>((out.size() - to) / 16);
        }
        level();
    }
    keep(in.size());
    align(out, 128);

    const auto place = [&](uint32_t from) {
        const auto next = std::upper_bound(moved.begin(), moved.end(), from, [](size_t value, const Moved& piece) { return value < piece.from; });
        const Moved& piece = *std::prev(next);
        if (from - piece.from > piece.size) bad("scenery address inside a mesh");
        return static_cast<uint32_t>(from - piece.from + piece.to);
    };
    const auto fix = [&](size_t at) {
        if (const uint32_t value = field(at)) set(out, place(static_cast<uint32_t>(at)), place(value));
    };
    for (size_t i = 0; i < frameCount && frames; ++i) fix(frames + kFrameSize * i + 12);
    for (size_t i = 0; i < pieceCount; ++i) {
        const size_t at = pieces + kPieceSize * i;
        if (!isMesh(at)) {
            fix(at);
            continue;
        }
        const Mesh& mesh = meshes.at(field(at));
        const Size size = sizeOfPiece(at);
        const size_t which = std::find_if(mesh.sizes.begin(), mesh.sizes.end(), [&](Size s) { return s.w == size.w && s.h == size.h; }) - mesh.sizes.begin();
        set(out, place(static_cast<uint32_t>(at)), mesh.places[which]);
        set(out, place(static_cast<uint32_t>(at + 4)), quads.at({field(at), which}));
    }
    for (const size_t at : {0x04, 0x18, 0x20, 0x24, 0x38, 0x4C, 0x54, 0x64, 0x78, 0x80}) fix(at);
    if (const uint32_t extra = field(0x6C)) {  // o mapa pequeno, que tem o mesmo formato das texturas dos personagens
        set(out, 0x6C, static_cast<uint32_t>(out.size()));
        append(out, shapes.picture(Bytes(in.begin() + extra, in.end())));
        align(out, 128);
    }
    return out;
}

// Uma fase (NOME.GOB): vários pacotes, um atrás do outro, com uma lista no começo.
constexpr size_t kGobEntry = 40, kSector = 2048;
Files ps2::unpackLevel(const Bytes& in) {
    Files out;
    for (size_t at = 0; get<uint8_t>(in, at); at += kGobEntry) {
        const auto start = get<uint32_t>(in, at + 32), size = get<uint32_t>(in, at + 36);
        const auto end = std::find(in.begin() + at, in.begin() + at + 32, 0);
        if (start > in.size() || size > in.size() - start) bad("the level ends too soon");
        out.emplace_back(std::string(in.begin() + at, end), Bytes(in.begin() + start, in.begin() + start + size));
    }
    return out;
}
Bytes ps2::packLevel(const Files& files) {
    Bytes out(kSector);
    if (files.size() >= kSector / kGobEntry) bad("level with too many files");
    for (size_t i = 0; i < files.size(); ++i) {
        std::copy(files[i].first.begin(), files[i].first.end(), out.begin() + kGobEntry * i);
        set(out, kGobEntry * i + 32, static_cast<uint32_t>(out.size())), set(out, kGobEntry * i + 36, static_cast<uint32_t>(files[i].second.size()));
        append(out, files[i].second);
        align(out, kSector);
    }
    return out;
}

namespace {

Bytes* fileIn(Files& files, const std::string& name) {
    const auto found = std::find_if(files.begin(), files.end(), [&](const auto& file) { return file.first == name; });
    return found == files.end() ? nullptr : &found->second;
}
const Bytes& needed(Files& files, const std::string& name) {
    const Bytes* const found = fileIn(files, name);
    if (!found) bad("missing: " + name);
    return *found;
}

// --- tabelas ---------------------------------------------------------------------------------

// Um .gdt: o nome dele e várias tabelas, com linhas e colunas com nome. Antes de cada quatro células vai um byte com o tipo delas. As tabelas "~~U:" têm textos
// de 16 bits, em endereço par.
struct Cell {
    uint8_t kind;  // 0 vazia, 1 número, 2 texto, 3 inteiro ou texto de 16 bits
    Bytes data;
};
struct Table {
    std::string name;
    std::vector<std::string> rows, columns;
    std::vector<std::vector<Cell>> cells;
    bool wide() const { return name.starts_with("~~U:"); }
};
struct Tables {
    std::string name;
    std::vector<Table> tables;
};

Tables readTables(const Bytes& in) {
    size_t at = 0;
    const auto text = [&] {
        const auto end = std::find(in.begin() + std::min(at, in.size()), in.end(), 0);
        if (end == in.end()) bad("the table ends too soon");
        std::string out(in.begin() + at, end);
        at = end - in.begin() + 1;
        return out;
    };
    Tables out{text(), {}};
    const auto count = get<uint16_t>(in, at);
    at += 2;
    for (int t = 0; t < count; ++t) {
        Table table{text(), {}, {}, {}};
        const auto rows = get<uint32_t>(in, at), columns = get<uint32_t>(in, at + 4);
        at += 8;
        if (rows > 65536 || columns > 256) bad("unknown table");
        for (uint32_t i = 0; i < rows; ++i) table.rows.push_back(text());
        for (uint32_t i = 0; i < columns; ++i) table.columns.push_back(text());
        table.cells.resize(rows);
        uint8_t kinds = 0;
        for (size_t i = 0; i < size_t{rows} * columns; ++i, kinds >>= 2) {
            if (i % 4 == 0) kinds = get<uint8_t>(in, at++);
            Cell cell{static_cast<uint8_t>(kinds & 3), {}};
            size_t size = cell.kind ? 4 : 0;
            if (cell.kind == 2) size = text().size() + 1, at -= size;
            if (cell.kind == 3 && table.wide())
                for (at += at % 2, size = 2; get<uint16_t>(in, at + size - 2);) size += 2;
            if (size > in.size() - at) bad("the table ends too soon");
            cell.data.assign(in.begin() + at, in.begin() + at + size);
            at += size;
            table.cells[i / columns].push_back(std::move(cell));
        }
        out.tables.push_back(std::move(table));
    }
    if (at != in.size()) bad("unknown table");
    return out;
}

Bytes writeTables(const Tables& from) {
    Bytes out;
    const auto text = [&](const std::string& value) { out.insert(out.end(), value.c_str(), value.c_str() + value.size() + 1); };
    text(from.name), put(out, static_cast<uint16_t>(from.tables.size()));
    for (const Table& table : from.tables) {
        text(table.name), put(out, static_cast<uint32_t>(table.rows.size())), put(out, static_cast<uint32_t>(table.columns.size()));
        for (const auto& row : table.rows) text(row);
        for (const auto& column : table.columns) text(column);
        size_t i = 0, kinds = 0;
        for (const auto& row : table.cells)
            for (const Cell& cell : row) {
                if (i % 4 == 0) kinds = out.size(), out.push_back(0);
                out[kinds] |= static_cast<uint8_t>(cell.kind << i++ % 4 * 2);
                if (cell.kind == 3 && table.wide() && out.size() % 2) out.push_back(0xFF);
                append(out, cell.data);
            }
    }
    return out;
}

Bytes withTexts(const Bytes& in, const std::map<std::pair<std::string, std::string>, std::u16string>& texts) {
    Tables all = readTables(in);
    for (Table& table : all.tables) {
        const size_t to = std::find(table.columns.begin(), table.columns.end(), "english") - table.columns.begin();
        if (!table.wide() || to == table.columns.size()) continue;
        for (size_t i = 0; i < table.rows.size(); ++i) {
            const auto text = texts.find({table.name.substr(4), table.rows[i]});
            if (text == texts.end()) continue;
            Cell& cell = table.cells[i][to];
            cell.kind = 3, cell.data.clear();
            for (const char16_t letter : text->second) put(cell.data, static_cast<uint16_t>(letter));
            put(cell.data, uint16_t{0});
        }
    }
    return writeTables(all);
}

Bytes withRows(const Bytes& in, const Bytes& fromPsp, bool (*wanted)(const std::string&)) {
    Tables ours = readTables(in);
    const Tables theirs = readTables(fromPsp);
    for (const Table& from : theirs.tables) {
        const auto to = std::find_if(ours.tables.begin(), ours.tables.end(), [&](const Table& table) { return table.name == from.name; });
        if (to == ours.tables.end()) continue;
        size_t next = 0;  // depois da linha que vem antes no PSP
        for (size_t i = 0; i < from.rows.size(); ++i) {
            const size_t at = std::find(to->rows.begin(), to->rows.end(), from.rows[i]) - to->rows.begin();
            const bool known = at < to->rows.size();
            if (wanted(from.rows[i])) {
                if (from.columns != to->columns) bad("table with other columns");
                if (known) to->cells[at] = from.cells[i];
                else to->rows.insert(to->rows.begin() + next, from.rows[i]), to->cells.insert(to->cells.begin() + next, from.cells[i]);
            }
            if (known) next = at + 1;
            else if (wanted(from.rows[i])) ++next;
        }
    }
    return writeTables(ours);
}

}  // namespace

Bytes lumpWithTexts(const Bytes& lump, const std::map<std::pair<std::string, std::string>, std::u16string>& texts) {
    Files files = unpackLump(lump);
    for (auto& [name, data] : files)
        if (name.ends_with(".gdt")) data = withTexts(data, texts);
    return packLump(files);
}

Bytes lumpFromPsp(const Bytes& lump) {
    const Files files = unpackLump(lump);
    const auto sizeFor = [&](const std::string& modelName) {
        const std::string wanted = modelName.substr(0, modelName.size() - 4) + ".tex";
        const auto found = std::find_if(files.begin(), files.end(), [&](const auto& file) { return file.first == wanted; });
        if (found == files.end()) bad("model without a texture");
        return sizeOf(found->second);
    };
    Files converted;
    for (const auto& [name, data] : files) {
        try {
            converted.emplace_back(name, name.ends_with(".tex") ? texture(data) : name.ends_with(".vif") ? model(data, sizeFor(name), name.starts_with("cape")) : data);
        } catch (const std::runtime_error& error) {
            bad(name + ": " + error.what());
        }
    }
    return packLump(converted);
}

Level levelFromPsp(const Bytes& gob, const Bytes& textures, const Bytes& likeIt) {
    Level out;
    Images images;
    out.textures = levelTextures(textures, images, [](uint8_t a) { return static_cast<uint8_t>((a * 128 + 127) / 255); });
    Files files = unpackLevel(gob), usual = unpackLevel(likeIt);
    if (usual.empty()) bad("empty PS2 level");
    Files sounds = unpackLump(usual.front().second);
    for (auto& [name, data] : files) {
        if (name == "env.lmp" || name == "waterenv.lmp") {  // os reflexos, iguais em todas as fases
            data = needed(usual, name);
            continue;
        }
        Files inside = unpackLump(data);
        for (auto& [part, bytes] : inside) {
            if (part.ends_with(".world")) {
                const Shapes shapes{[&](uint32_t at, Size size) { return strips(bytes, at, size, false); },
                                    [&](uint32_t at) { return std::vector{std::pair<size_t, size_t>(at, at + get<uint32_t>(bytes, at + 4) + get<uint32_t>(bytes, at + 8))}; }, true, sceneryPicture};
                bytes = world(bytes, images, shapes);
            }
            else if (part.ends_with("_dialog.bin")) bytes = needed(sounds, part);
        }
        data = packLump(inside);
    }
    out.gob = packLevel(files);
    return out;
}

// O script pergunta "isto é um PSP?" antes de seguir para a fase nova; o jogo do PS2 não tem essa pergunta. A resposta entra no lugar dela.
static void answerPlatform(Bytes& amx) {
    constexpr uint32_t kCall = 123, kConstant = 11;
    const auto code = get<uint32_t>(amx, 12), data = get<uint32_t>(amx, 16), natives = get<uint32_t>(amx, 36), end = get<uint32_t>(amx, 40);
    if (code > data || data > amx.size() || natives > end || end > data) bad("unknown script");
    int answers = 0;
    for (uint32_t at = natives, index = 0; at < end; at += 8, ++index) {
        const size_t name = get<uint32_t>(amx, at + 4);
        const std::string_view asked("isPlatformPSP\0", 14), known("getv\0", 5);  // getv: qualquer uma que exista, já que ninguém mais chama esta
        if (name > amx.size() || amx.size() - name < asked.size() || std::memcmp(&amx[name], asked.data(), asked.size())) continue;
        std::memcpy(&amx[name], known.data(), known.size());
        for (size_t i = code; i + 8 <= data; i += 4) {
            if (get<uint32_t>(amx, i) != kCall || get<uint32_t>(amx, i + 4) != index) continue;
            const uint32_t yes[2] = {kConstant, 1};
            std::memcpy(&amx[i], yes, sizeof yes), ++answers;
        }
    }
    if (answers != 1) bad("unknown script");
}

Bytes levelWithScript(const Bytes& gob, const Bytes& fromPsp) {
    Files files = unpackLevel(gob), theirs = unpackLevel(fromPsp);
    if (files.empty() || theirs.empty()) bad("empty level");
    Files inside = unpackLump(files.front().second), script = unpackLump(theirs.front().second);
    Bytes* const own = fileIn(inside, "level.amx");
    if (!own) bad("level without a script");
    *own = needed(script, "level.amx");
    answerPlatform(*own);
    files.front().second = packLump(inside);
    return packLevel(files);
}

Bytes lumpWithRows(const Bytes& lump, const Bytes& fromPsp, bool (*wanted)(const std::string& row)) {
    Files files = unpackLump(lump), theirs = unpackLump(fromPsp);
    for (auto& [name, data] : files)
        if (name.ends_with(".gdt"))
            if (const Bytes* const from = fileIn(theirs, name)) data = withRows(data, *from, wanted);
    return packLump(files);
}

Bytes lumpWithNames(const Bytes& lump, const std::string& like, const std::vector<std::string>& rows, const std::string& text) {
    Bytes wide;
    for (const char letter : text + '\0') wide.push_back(static_cast<uint8_t>(letter)), wide.push_back(0);
    Files files = unpackLump(lump);
    bool found = false;
    for (auto& [name, data] : files) {
        if (!name.ends_with(".gdt")) continue;
        Tables all = readTables(data);
        for (Table& table : all.tables) {
            const auto at = std::find(table.rows.begin(), table.rows.end(), like);
            if (!table.wide() || at == table.rows.end()) continue;
            std::vector<Cell> cells = table.cells[at - table.rows.begin()];
            for (Cell& cell : cells)
                if (cell.kind == 3) cell.data = wide, found = true;
            for (const std::string& row : rows)
                if (std::find(table.rows.begin(), table.rows.end(), row) == table.rows.end()) table.rows.push_back(row), table.cells.push_back(cells);
        }
        data = writeTables(all);
    }
    if (!found) bad("missing the name of the level " + like);
    return packLump(files);
}

Bytes lumpInLanguage(const Bytes& lump, const std::string& language) {
    const auto column = [](const Table& table, const std::string& name) {  // o disco escreve "French" numa tabela e "french" em outra
        return std::find_if(table.columns.begin(), table.columns.end(), [&](const std::string& own) {
            return std::equal(own.begin(), own.end(), name.begin(), name.end(), [](unsigned char a, unsigned char b) { return std::tolower(a) == b; });
        }) - table.columns.begin();
    };
    Files files = unpackLump(lump);
    for (auto& [name, data] : files) {
        if (!name.ends_with(".gdt")) continue;
        Tables all = readTables(data);
        for (Table& table : all.tables) {
            const size_t to = column(table, "english"), from = column(table, language), count = table.columns.size();
            if (!table.wide() || to >= count || from >= count) continue;
            for (std::vector<Cell>& row : table.cells)
                if (row[from].kind == 3 && row[from].data.size() > 2) row[to] = row[from];
        }
        data = writeTables(all);
    }
    return packLump(files);
}

namespace {

// O filme do menu inicial (.swb, o Flash do jogo): cada peça é código e tamanho, com o corpo atrás. A página de desafios já está no do PS2; só falta a linha que leva
// a ela, que no PSP fica na tela inicial. Aqui entra na de extras: apagada até a campanha acabar, como lá.
enum : uint32_t { kShowFrame = 1, kAction = 12, kPlace = 26, kButton = 34, kClip = 39 };
constexpr uint16_t kExtrasClip = 194, kExtrasButton = 195, kCrossKey = 0xC200;
constexpr uint8_t kLastRow = 11, kNewRow = 10;  // os lugares da terceira linha e da nova na pilha de desenho
constexpr int kExtrasFrame = 245;
constexpr uint8_t kMissionsFrame = 203;

struct Piece { uint32_t code; Bytes body; bool large; };  // `large`: o tamanho vem num número à parte

std::vector<Piece> pieces(const Bytes& in, size_t at) {
    std::vector<Piece> out;
    while (at < in.size()) {
        const auto word = get<uint16_t>(in, at);
        uint32_t size = word & 63;
        const bool large = size == 63;
        at += 2;
        if (large) size = get<uint32_t>(in, at), at += 4;
        if (size > in.size() - at) bad("the menu ends too soon");
        out.push_back({static_cast<uint32_t>(word >> 6), Bytes(in.begin() + at, in.begin() + at + size), large});
        at += size;
    }
    return out;
}

void putPieces(Bytes& to, const std::vector<Piece>& all) {
    for (const Piece& piece : all) {
        const bool large = piece.large || piece.body.size() >= 63;
        put(to, static_cast<uint16_t>(piece.code << 6 | (large ? 63 : piece.body.size())));
        if (large) put(to, static_cast<uint32_t>(piece.body.size()));
        append(to, piece.body);
    }
}

// O script do filme, montado de trás para a frente: cada pulo leva o tamanho do que pula.
Bytes script(std::initializer_list<Bytes> parts) {
    Bytes out;
    for (const Bytes& part : parts) append(out, part);
    return out;
}
Bytes raw(std::string_view bytes) { return Bytes(bytes.begin(), bytes.end()); }
Bytes push(const std::string& text) {
    Bytes out{0x96};
    put(out, static_cast<uint16_t>(text.size() + 2)), out.push_back(0);
    append(out, raw(text)), out.push_back(0);
    return out;
}
Bytes assign(const std::string& name, const std::string& value) { return script({push(name), push(value), {0x1D}}); }
Bytes jump(uint8_t kind, size_t over) { return {kind, 2, 0, static_cast<uint8_t>(over), static_cast<uint8_t>(over >> 8)}; }
Bytes when(const std::string& name, const std::string& value, const Bytes& then) {  // name == value ? then : segue
    return script({push(name), {0x1C}, push(value), {0x0E, 0x12}, jump(0x9D, then.size()), then});
}
Bytes tell(const std::string& clip, const std::string& label) {  // para nesse quadro do clipe, sem tocar
    Bytes out{0x8B};
    put(out, static_cast<uint16_t>(clip.size() + 1)), append(out, raw(clip)), out.push_back(0);
    out.push_back(0x8C), put(out, static_cast<uint16_t>(label.size() + 1)), append(out, raw(label)), out.push_back(0);
    return script({out, {0x8B, 1, 0, 0}});
}

size_t only(const Bytes& in, const Bytes& what) {
    const auto found = std::search(in.begin(), in.end(), what.begin(), what.end());
    if (found == in.end() || std::search(found + 1, in.end(), what.begin(), what.end()) != in.end()) bad("unknown first menu");
    return static_cast<size_t>(found - in.begin());
}
void grow(Bytes& in, size_t at, size_t more) {
    const auto now = get<uint16_t>(in, at);
    in[at] = static_cast<uint8_t>(now + more), in[at + 1] = static_cast<uint8_t>((now + more) >> 8);
}

void addRow(Bytes& clip) {
    using namespace std::string_view_literals;
    const Bytes head(clip.begin(), clip.begin() + 4), third = raw("\x1A\0\x0A\x0B\0"sv);
    std::vector<Piece> out;
    int rows = 0;
    for (const Piece& piece : pieces(clip, 4)) {
        out.push_back(piece);
        if (piece.code != kPlace || get<uint16_t>(piece.body, 1) != kLastRow) continue;
        Bytes body = piece.body;
        body[1] = kNewRow;
        if (!rows++) {
            body[only(body, third) + 2] = 0x0B, body[only(body, raw("\x1A\0\x0B\x0B\0"sv)) + 3] = 0x0F;  // 26 pontos abaixo
            body[only(body, raw("m2\0"sv)) + 1] = '3';
        }
        out.push_back({kPlace, body, piece.large});
    }
    if (rows != 12) bad("unknown first menu");
    clip = head;
    putPieces(clip, out);
}

void addChoice(Bytes& button) {
    const Bytes open = script({assign("bChallenge", "1"), assign("prev5", "0"), {0x81, 2, 0, kMissionsFrame, 0, 0x06}});
    size_t record = 3 + get<uint16_t>(button, 3);
    while (get<uint16_t>(button, record + 2) != kCrossKey) {
        if (!get<uint16_t>(button, record)) bad("unknown first menu");
        record += get<uint16_t>(button, record);
    }
    const size_t next = record + get<uint16_t>(button, record);
    const size_t at = only(button, script({push("prev5"), push("feVar"), {0x1C, 0x1D}}));
    if (next == record || next > button.size() || at < record || at > next) bad("unknown first menu");
    const Bytes added = when("feVar", "3", script({open, jump(0x99, next - 1 - at)}));  // o último byte é o fim do script
    std::vector<size_t> outer;  // os "se" que abraçam o lugar
    for (size_t i = record; i + 5 <= at; ++i)
        if (button[i] == 0x12 && button[i + 1] == 0x9D && button[i + 2] == 2 && !button[i + 3] && i + 6 + get<uint16_t>(button, i + 4) + 1 == next) outer.push_back(i + 4);
    if (outer.size() != 2) bad("unknown first menu");
    for (const size_t place : outer) grow(button, place, added.size());
    grow(button, record, added.size());
    button.insert(button.begin() + at, added.begin(), added.end());
}

}  // namespace

Bytes menuWithChallenges(const Bytes& lump) {
    Files files = unpackLump(lump);
    const auto menu = std::find_if(files.begin(), files.end(), [](const auto& file) { return file.first.ends_with(".swb"); });
    if (menu == files.end()) bad("missing the first menu");
    Bytes& movie = menu->second;
    const size_t start = 8 + (5 + 4 * (get<uint8_t>(movie, 8) >> 3) + 7) / 8 + 4;
    std::vector<Piece> all = pieces(movie, start);
    const Bytes lastText = script({push("m2/:text"), push("gs65"), {0x1D}});
    const Bytes three = script({assign("nItems", "3"), {0}});
    int frame = 1, done = 0;
    for (Piece& piece : all) {
        Bytes& body = piece.body;
        if (piece.code == kShowFrame) ++frame;
        else if (piece.code == kClip && get<uint16_t>(body, 0) == kExtrasClip) addRow(body), ++done;
        else if (piece.code == kButton && get<uint16_t>(body, 0) == kExtrasButton) addChoice(body), ++done;
        else if (piece.code == kAction && std::search(body.begin(), body.end(), lastText.begin(), lastText.end()) != body.end()) {
            const Bytes text = assign("m3/:text", "gs53");
            body.insert(body.begin() + only(body, lastText) + lastText.size(), text.begin(), text.end()), ++done;
        } else if (piece.code == kAction && frame == kExtrasFrame && body == three) {
            body = script({assign("nItems", "4"), when("gameWon", "0", script({assign("nItems", "3"), tell("/Extras/m3", "gray")})), {0}}), ++done;
        }
    }
    if (done != 4) bad("unknown first menu");
    movie.resize(start);
    putPieces(movie, all);
    for (int i = 0; i < 4; ++i) movie[4 + i] = static_cast<uint8_t>(movie.size() >> 8 * i);
    return packLump(files);
}

}  // namespace jlh::app
