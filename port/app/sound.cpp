// O som do jogo, ligado ao misturador nativo (port/audio). No console, o jogo manda registradores ao chip de som e conversa com um módulo próprio
// (HELLO.IRX) que toca as músicas; aqui os mesmos pedidos vão direto ao misturador. A escolha dos sons, volumes e vozes é do código do jogo.
#include "../../decomp/include/function_names.h"
#include "sound.hpp"

#include <algorithm>
#include <cstdio>
#include <mutex>
#include <utility>
#include <vector>

#include "../audio/output.hpp"
#include "console.hpp"
#include "disc.hpp"

using namespace jlh::app;
using jlh::audio::Mixer;

namespace {

constexpr uint32_t kIopMemory = 2 << 20;
constexpr int kStreams = Mixer::kStreams;

Mixer g_mixer;
std::mutex g_lock;  // o misturador e a memória abaixo são lidos pela thread da placa de som
uint8_t g_iop[kIopMemory];  // a memória que no console é do processador de som: o jogo guarda ali as músicas que estão tocando

struct Piece {  // uma música, ou o pedaço seguinte dela
    char name[0x14];
    int32_t position, left, start, size, pitch, sides, loop, flags;
};
static_assert(sizeof(Piece) == 0x34);
struct Stream {
    char name[0x14];
    int32_t position, left, start, size, flags, ahead, unused, bufferSize;
    uint32_t buffer;
    int32_t pitch, sides, loop;
    Piece next[8];
    int32_t waiting;
};
static_assert(sizeof(Stream) == 0x1E8);
struct Status { int32_t written, read, volume, played; };

Stream* streams() { return &at<Stream>(0x0069ACD0); }
Status* statuses() { return &at<Status>(0x00699C78); }
int32_t& g_queued = word(0x003F7FAC);
int8_t& g_readDone = at<int8_t>(0x003F7FB0);
// A leitura do disco em andamento.
int8_t& g_reading = at<int8_t>(0x003FB060);
int32_t& g_readStream = word(0x003FB064);
int32_t& g_readSize = word(0x003FB068);
int32_t& g_readPitch = word(0x003FB06C);
int32_t& g_readSides = word(0x003FB070);
int32_t& g_readAhead = word(0x003FB074);

uint8_t* iop(uint32_t address, uint32_t size) {
    if (address > kIopMemory || size > kIopMemory - address) fail("endereço do processador de som fora da memória: %x + %x", address, size);
    return g_iop + address;
}

// Registradores do chip que o jogo usa. O número junta o núcleo, a voz e o parâmetro.
void setParameter(uint32_t reg, int32_t value) {
    const int core = reg & 1, voice = reg >> 1 & 31;
    const uint32_t which = reg & 0xFFC0;
    value &= 0xFFFF;
    if (which == 0x980 || which == 0xA80) return g_mixer.setMaster(core, which == 0xA80, value);
    if (voice >= Mixer::kVoices) return;
    if (which == 0x000 || which == 0x100) g_mixer.setVolume(core, voice, which == 0x100, value);
    else if (which == 0x200) g_mixer.setPitch(core, voice, value);
}

void setAddress(uint32_t reg, uint32_t value) {
    const int core = reg & 1, voice = reg >> 1 & 31;
    if (voice >= Mixer::kVoices) return;
    if ((reg & 0xFFC0) == 0x2040) g_mixer.setStart(core, voice, value);
    else if ((reg & 0xFFC0) == 0x2140) g_mixer.setLoop(core, voice, value);
}

void setSwitch(uint32_t reg, uint32_t value) {
    if ((reg & 0xFFFE) == 0x1500) g_mixer.keyOn(reg & 1, value);
    else if ((reg & 0xFFFE) == 0x1600) g_mixer.keyOff(reg & 1, value);
}

// Os pedidos do módulo de som do jogo.
struct Request { int32_t stream, a, b; int16_t sides, first; };
int32_t request(int32_t command, const void* data = nullptr) {
    const std::lock_guard hold(g_lock);
    Request r{};
    if (data) std::memcpy(&r, data, sizeof r);
    if (command >= 0x30 && command <= 0x70 && command != 0x50 && (r.stream < 0 || r.stream >= kStreams)) fail("não existe a música %d", r.stream);
    Status* const reply = &at<Status>(0x0069B2C0);
    switch (command) {
    case 0x20: g_mixer.pauseStreams(false); break;
    case 0x30: g_mixer.openStream(r.stream, iop(static_cast<uint32_t>(r.a), static_cast<uint32_t>(r.b)), static_cast<uint32_t>(r.b)); break;
    case 0x40: g_mixer.queueStream(r.stream, r.a, r.sides != 0, r.first & 1); break;
    case 0x50:
        for (int i = 0; i < kStreams; ++i) {
            const Mixer::Status now = g_mixer.status(i);
            reply[i] = {now.written, now.read, now.volume, now.played};
        }
        break;
    case 0x60: g_mixer.stopStream(r.stream); break;
    case 0x70: g_mixer.setStreamVolume(r.stream, r.a); break;
    case 0x80: {
        int32_t values[4];
        std::memcpy(values, data, sizeof values);
        g_mixer.setStreamScales(values[0] != 0, {values[1], values[2], values[3]});
        break;
    }
    case 0xA0: g_mixer.pauseStreams(true); break;
    case 0xB0: case 0xC0: break;  // no console, param o relógio do módulo enquanto os efeitos são enviados
    default: fail("pedido de som desconhecido: %x", command);
    }
    return reply->written;
}

// Quando uma música acaba, entra a seguinte da fila; se for para trocar, a atual antes some aos poucos.
bool nextPieces() {
    request(0x50);
    std::memcpy(statuses(), &at<Status>(0x0069B2C0), kStreams * sizeof(Status));
    bool changed = false;
    for (int32_t i = 0; i < kStreams; ++i) {
        Stream& s = streams()[i];
        if (!s.waiting) continue;
        const int32_t flags = s.next[0].flags;
        if ((flags & 4 && s.left) || flags & 8) continue;
        if (flags & 2) {
            const Request r{i, 0, 0, 0, 0};
            if (statuses()[i].volume) {
                request(0x70, &r);
                continue;
            }
            request(0x60, &r);
        }
        const Piece piece = s.next[0];
        for (int32_t k = 0; k < s.waiting - 1; ++k) s.next[k] = s.next[k + 1];
        --s.waiting;
        std::strcpy(s.name, piece.name);
        s.flags = piece.flags, s.position = piece.position, s.start = piece.start, s.size = piece.size, s.left = piece.left;
        s.pitch = piece.pitch, s.loop = piece.loop, s.sides = piece.sides, s.unused = statuses()[i].written;
        const Request loud{i, 0x3FFF, 0, 0, 0};
        request(0x70, &loud);
        if (s.ahead) {
            const Request r{i, s.ahead, s.pitch, static_cast<int16_t>(s.sides), 1};
            request(0x40, &r);
            s.ahead = 0;
        }
        changed = true;
    }
    return changed;
}

// O começo da próxima leitura do disco para o buffer da música.
void read(Stream& s, int32_t index, const char* name, int32_t position, int32_t size, uint32_t to) {
    g_reading = 1, g_readStream = index, g_readPitch = s.pitch, g_readSides = s.sides;
    call(0x00176558, name, s.buffer + to, &g_readDone, (size + 0x7FF) & ~0x7FF, position);
}

std::FILE* g_wav = nullptr;
uint32_t g_wavBytes = 0;

void wavHeader() {
    const uint32_t rate = jlh::audio::kRate, head[] = {0x46464952, 36 + g_wavBytes, 0x45564157, 0x20746D66, 16, 0x00020001, rate, rate * 4, 0x00100004, 0x61746164, g_wavBytes};
    std::fseek(g_wav, 0, SEEK_SET);
    std::fwrite(head, 1, sizeof head, g_wav);
}

void render(size_t frames, int16_t* out) {
    const std::lock_guard hold(g_lock);
    g_mixer.render(frames, out);
}

}  // namespace

namespace jlh::app {

void withMixer(const std::function<void(Mixer&)>& use) {
    const std::lock_guard hold(g_lock);
    use(g_mixer);
}

// Tudo o que é fala (as reações dos heróis, FUN_001c87a0, e as dos scripts, script_startAudio) toca na fila do meio, e nada mais toca nela.
void setVoiceVolume(int percent) {
    withMixer([percent](Mixer& mixer) { mixer.setStreamLevel(1, percent * 0x100 / 100); });
}

void openSound() { audio::startOutput(render); }

void soundFrame() {
    int16_t samples[2 * audio::kRate / 60];
    render(audio::kRate / 60, samples);
    if (g_wav) g_wavBytes += static_cast<uint32_t>(std::fwrite(samples, 1, sizeof samples, g_wav));
}

void recordSound(const std::string& path) {
    g_wav = std::fopen(path.c_str(), "wb");
    if (!g_wav) fail("não consegui criar %s", path.c_str());
    wavHeader();
}

void closeSound() {
    if (!g_wav) return;
    wavHeader();
    std::fclose(std::exchange(g_wav, nullptr));
}

void adoptSound(const std::string& state) {
    std::vector<uint8_t> chip(Mixer::kMemory);
    std::FILE* const file = std::fopen((state + ".sound").c_str(), "rb");
    if (!file) return;
    if (std::fread(chip.data(), 1, chip.size(), file) != chip.size() || std::fread(g_iop, 1, kIopMemory, file) != kIopMemory) fail("%s.sound está incompleto", state.c_str());
    std::fclose(file);
    g_mixer.upload(0, chip.data(), chip.size());
    const int32_t volume = static_cast<int32_t>(at<float>(0x003FB09C) * 16383.0f);
    for (const bool right : {false, true}) g_mixer.setMaster(0, right, 0x3FFF), g_mixer.setMaster(1, right, volume);
    // As linhas do módulo original, uma por música: buffer, tamanho, escrita, leitura, (4 sem uso aqui), tocados, volume, alvo, escala, marcas, fila.
    constexpr uint32_t kLine = 0x230;
    const auto value = [](uint32_t from) { int32_t v; std::memcpy(&v, g_iop + from, 4); return v; };
    uint32_t found = 0;
    for (uint32_t from = 0; from + 3 * kLine <= kIopMemory && !found; from += 4) {
        bool same = true;
        for (uint32_t i = 0; i < 3 && same; ++i)
            same = value(from + i * kLine) == static_cast<int32_t>(streams()[i].buffer) && value(from + i * kLine + 4) == streams()[i].bufferSize;
        if (same && streams()[0].buffer) found = from;
    }
    if (!found) fail("não achei as músicas em %s.sound", state.c_str());
    int32_t scales[kStreams];
    for (int i = 0; i < kStreams; ++i) {
        const uint32_t line = found + static_cast<uint32_t>(i) * kLine;
        const uint32_t size = static_cast<uint32_t>(value(line + 4));
        g_mixer.openStream(i, iop(static_cast<uint32_t>(value(line)), size), size);
        for (int32_t k = 0; k < value(line + 0x228); ++k) {
            const uint32_t piece = line + 0x28 + 16 * static_cast<uint32_t>(k);
            g_mixer.queueStream(i, value(piece + 8), value(piece + 4) != 0, value(piece + 12) & 1);
        }
        g_mixer.resumeStream(i, {value(line + 8), value(line + 12), value(line + 0x18), value(line + 0x14)}, value(line + 0x1C));
        scales[i] = value(line + 0x20);
    }
    g_mixer.setStreamScales(word(0x003F7F84) != 0, scales);
}

}  // namespace jlh::app

extern "C" {

// Memória do processador de som.
int32_t sceSifAllocIopHeap(int32_t size) {
    static uint32_t next = 0x00001000;
    const uint32_t at = next;
    iop(at, static_cast<uint32_t>(size));
    next += (static_cast<uint32_t>(size) + 0xFF) & ~0xFFu;
    return static_cast<int32_t>(at);
}

int32_t sceSdRemoteInit() { return 0; }                                                          // sceSdRemoteInit
void sceSifInitRpc(int32_t) {}                                                                 // sceSifInitRpc
int32_t sceSifBindRpc(uint32_t client, int32_t, int32_t) { return word(client + 0x24) = 1, 0; }  // sceSifBindRpc: o serviço atendeu

// sceSifCallRpc: só o módulo de som do jogo atende.
int32_t sceSifCallRpc(uint32_t client, int32_t command, int32_t, const void* data) {
    if (client != 0x0069B288) return -1;
    request(command, data);
    return 0;
}

// Copia do jogo para a memória do processador de som.
int32_t iop_copy_memory(const void* from, uint32_t to, int32_t size, int32_t) {
    std::memcpy(iop(to, static_cast<uint32_t>(size)), from, static_cast<uint32_t>(size));
    return 0;
}

// sceSdRemote: um comando da biblioteca do chip.
int32_t sceSdRemote(int32_t, int32_t command, int32_t a, int32_t b, uint32_t from, uint32_t to, uint32_t size) {
    const std::lock_guard hold(g_lock);
    switch (command) {
    case 0x8010: setParameter(static_cast<uint32_t>(a), b); return 0;
    case 0x8030: setSwitch(static_cast<uint32_t>(a), static_cast<uint32_t>(b)); return 0;
    case 0x8040: return (a & ~1) == 0x1700 ? static_cast<int32_t>(g_mixer.ended(a & 1)) : 0;
    case 0x80D0: g_mixer.upload(to, iop(from, size), size); return static_cast<int32_t>(size);
    case 0x80F0: return 1;  // o envio já terminou
    default: return 0;
    }
}

// Os volumes gerais. O primeiro núcleo do chip toca dentro do segundo.
void sound_init_spu() {
    const std::lock_guard hold(g_lock);
    const int32_t volume = static_cast<int32_t>(at<float>(0x003FB09C) * 16383.0f);
    for (const bool right : {false, true}) g_mixer.setMaster(0, right, 0x3FFF), g_mixer.setMaster(1, right, volume);
}

// Fim do quadro: os registradores que o jogo juntou e as vozes que começam e param.
void sound_flush_voices() {
    struct Item { uint16_t command, reg; int32_t value; };
    const std::lock_guard hold(g_lock);
    const Item* const items = &at<Item>(0x00699CC0);
    for (int32_t i = 0; i < g_queued; ++i) {
        if (items[i].command == 1) setParameter(items[i].reg, items[i].value);
        else if (items[i].command == 2) setSwitch(items[i].reg, static_cast<uint32_t>(items[i].value));
        else if (items[i].command == 3) setAddress(items[i].reg, static_cast<uint32_t>(items[i].value));
    }
    g_queued = 0;
    for (int core = 0; core < Mixer::kCores; ++core) {
        uint32_t& on = at<uint32_t>(0x003FB088 + 4 * core);
        uint32_t& off = at<uint32_t>(0x003FB090 + 4 * core);
        g_mixer.keyOn(core, on & ~off), g_mixer.keyOff(core, off);
        on = off = 0;
    }
}

// Um buffer para cada uma das três músicas.
void stream_alloc_buffers() {
    for (int32_t i = 0; i < kStreams; ++i) {
        Stream& s = streams()[i];
        s.bufferSize = word(0x003A5CC0 + 4 * static_cast<uint32_t>(i));
        s.buffer = static_cast<uint32_t>(sceSifAllocIopHeap(s.bufferSize + 0x1000)) + 0x800;
        s.position = 0, s.name[0] = 0;
        const Request r{i, static_cast<int32_t>(s.buffer), s.bufferSize, 0, 0};
        request(0x30, &r);
    }
    request(0x20);
}

// Para uma música e esquece a fila dela.
void stream_stop(int32_t i) {
    Stream& s = streams()[i];
    s.name[0] = 0, s.left = s.size = s.waiting = s.flags = s.ahead = 0;
    std::memset(s.next, 0, sizeof s.next);
    const Request r{i, 0, 0, 0, 0};
    request(0x60, &r);
}

// Cala tudo: emissores, músicas e vozes.
void sound_reset() {
    for (uint32_t i = 0; i < 32; ++i) at<int8_t>(0x00696A10 + 0x50 * i + 4) = 0;
    for (int32_t i = 0; i < kStreams; ++i) {
        const Request r{i, 0, 0, 0, 0};
        request(0x60, &r);
    }
    for (uint32_t i = 0; i < 43; ++i) {
        const uint32_t core = at<uint8_t>(0x003A5C68 + 2 * i), bit = 1u << at<uint8_t>(0x003A5C69 + 2 * i);
        at<uint32_t>(0x003FB090 + 4 * core) |= bit;
        at<uint32_t>(0x003FB088 + 4 * core) &= ~bit;
        at<uint16_t>(0x006979D8 + 0x14 * i + 4) = 0;
    }
}

// A cada quatro quadros: entrega ao misturador o que chegou do disco e pede o próximo pedaço.
void stream_update_all() {
    if (call<int32_t>(0x001767C8) || !g_readDone) return;
    if (g_reading) {
        g_reading = 0;
        Stream& s = streams()[g_readStream];
        const bool first = s.start == s.position;
        s.position += g_readSize, s.left -= g_readSize;
        if (g_readAhead > 0 && (s.name[0] || (s.waiting && s.next[0].name[0]))) s.ahead += std::exchange(g_readAhead, 0);
        if (s.name[0]) {
            const Request r{g_readStream, g_readSize, g_readPitch, static_cast<int16_t>(g_readSides), first};
            if (g_readSize > 0) request(0x40, &r);
            if (!s.left && s.flags & 1) {  // de volta ao ponto de repetição
                const int32_t skip = s.loop * 2 & ~0x7FF;
                s.position = s.start + skip, s.left = s.size - skip;
            }
        }
    }
    if (nextPieces()) return;
    for (int32_t i = 0; i < kStreams; ++i) {
        Stream& s = streams()[i];
        if (!s.buffer) continue;
        const int32_t to = (statuses()[i].written + s.ahead) % s.bufferSize, used = (to - statuses()[i].read + s.bufferSize) % s.bufferSize;
        int32_t room = s.bufferSize - used - 0x800;
        if (room < s.bufferSize / 2) continue;
        room = std::min(room, s.bufferSize - to) & ~0x7FF;
        if (room <= 0) continue;
        if (s.name[0] && s.left > 0 && call<int32_t>(0x001761D0, s.name)) {
            const int32_t size = std::min(room, s.left);
            read(s, i, s.name, s.position, size, static_cast<uint32_t>(to));
            g_readSize = size, g_readAhead = 0;
            return;
        }
        Piece& next = s.next[0];
        if (!(s.flags & 1) && s.waiting > 0 && next.name[0] && next.left > 0 && call<int32_t>(0x001761D0, next.name)) {
            const int32_t size = std::min(room, next.left);
            read(s, i, next.name, next.position, size, static_cast<uint32_t>(to));
            next.position += size, next.left -= size;
            g_readSize = 0, g_readAhead = size;
            return;
        }
    }
}

// Leitura de um arquivo do disco para a memória do processador de som; done vira 1 no fim.
int32_t sceCdReadIOPMem(uint32_t sector, uint32_t count, uint32_t to, const void*) {  // sceCdReadIOPMem
    std::vector<uint8_t> data(count * 2048);
    readDisc(sector, count, data.data());
    const std::lock_guard hold(g_lock);
    std::memcpy(iop(to, static_cast<uint32_t>(data.size())), data.data(), data.size());
    return 1;
}

int32_t disc_file_list(const char* name) { return call<int32_t>(0x00176280, name, 0, 0, 0); }  // o arquivo existe?

void disc_read_async(const char* name, uint32_t to, int8_t* done, int32_t size, int32_t from) {
    uint32_t sector = 0, whole = 0;
    if (!call<int32_t>(0x00176280, name, &sector, &whole, 0)) fail("o jogo pediu um arquivo que não está no disco: %s", name);
    at<int8_t*>(0x003FADFC) = done;
    *done = 0;
    int32_t* const wanted = &word(0x005B6178);
    wanted[0] = 2;
    wanted[1] = static_cast<int32_t>(sector) + (from >> 11);
    wanted[2] = ((size ? size : static_cast<int32_t>(whole)) + 0x7FF) >> 11;
    wanted[3] = static_cast<int32_t>(to);
    call(0x00175DF0);
    at<int8_t>(0x003F7BC0) = 1;
}

}  // extern "C"
