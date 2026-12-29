// O som do jogo: 48 vozes de amostras comprimidas (ADPCM) e três músicas, somadas em estéreo a 48 kHz. Só tem o que o jogo usa do chip
// original: volume, tom, início e fim das vozes. Sem eco, ruído ou rampas de volume, que ele nunca liga.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace jlh::audio {

constexpr int kRate = 48000;

// Um bloco de 16 bytes vira 28 amostras; `history` são as duas últimas do anterior.
void decodeBlock(const uint8_t* block, int16_t* out, int32_t (&history)[2]);

// Lê amostras em sequência na velocidade pedida (0x1000 = 48 kHz), com a interpolação de 4 pontos do chip.
class Resampler {
public:
    template <class Next> int32_t step(uint32_t pitch, const Next& next) {
        const int32_t out = value();
        for (position_ += pitch; position_ >= 0x1000; position_ -= 0x1000) {
            last_[0] = last_[1], last_[1] = last_[2], last_[2] = last_[3];
            last_[3] = next();
        }
        return out;
    }
    void reset() { *this = {}; }

private:
    int32_t value() const;
    uint32_t position_ = 0;
    int32_t last_[4] = {};
};

class Mixer {
public:
    static constexpr uint32_t kMemory = 2 << 20;
    static constexpr int kCores = 2, kVoices = 24, kStreams = 3;

    Mixer() : memory_(kMemory) {}

    // Vozes. Volumes de 0 a 0x3FFF.
    void setVolume(int core, int voice, bool right, int32_t volume) { at(core, voice).volume[right] = volume; }
    void setPitch(int core, int voice, int32_t pitch) { at(core, voice).pitch = pitch & 0x3FFF; }
    void setStart(int core, int voice, uint32_t address) { at(core, voice).start = address % kMemory; }
    void setLoop(int core, int voice, uint32_t address) { at(core, voice).loop = address % kMemory; }
    void keyOn(int core, uint32_t voices);
    void keyOff(int core, uint32_t voices);
    uint32_t ended(int core) const { return ended_[core]; }  // as que chegaram ao fim da amostra desde o último início
    void setMaster(int core, bool right, int32_t volume) { master_[core][right] = volume; }
    void upload(uint32_t address, const uint8_t* data, size_t size);

    // Músicas. O jogo enche um buffer circular; aqui ele é consumido em pedaços de 2 KB (ou 1 KB, se um canal só alimenta os dois lados).
    struct Status { int32_t written, read, volume, played; };
    void openStream(int stream, const uint8_t* buffer, uint32_t size);
    void queueStream(int stream, int32_t size, bool stereo, bool restartsCount);
    void stopStream(int stream);
    void setStreamVolume(int stream, int32_t volume) { streams_[stream].target = volume; }
    void setStreamLevel(int stream, int32_t level) { levels_[stream] = level; }  // de quem joga, por cima dos volumes do jogo; 0x100: como ele pede
    void setStreamScales(bool stereo, const int32_t (&scales)[kStreams]);
    Status status(int stream) const;
    void resumeStream(int stream, const Status& at, int32_t target);  // continua de um estado guardado
    void pauseStreams(bool paused) { paused_ = paused; }

    // Som já descomprimido, dos vídeos: toca de `start` em diante no ritmo certo. O que não chegar a tempo vira silêncio, sem atrasar o resto.
    static constexpr int kClips = 2;
    void startClip(int clip, int rate) { clips_[clip] = Clip{rate, clips_[clip].volume, 0, 0, {}}; }
    void pushClip(int clip, const int16_t* samples, size_t frames, int channels);
    void stopClip(int clip) { clips_[clip].rate = 0, clips_[clip].samples.clear(); }
    void setClipVolume(int clip, float volume) { clips_[clip].volume = volume; }
    uint64_t clipClock(int clip) const { return clips_[clip].clock; }  // há quanto tempo toca, em 1/48000 de segundo
    bool clipEnded(int clip) const;

    void render(size_t frames, int16_t* out);  // estéreo intercalado

private:
    struct Voice {
        int32_t volume[2] = {}, pitch = 0;
        uint32_t start = 0, loop = 0, next = 0;
        int32_t level = 0;  // do envelope, até 0x7FFF
        enum { kOff, kOn, kRelease } state = kOff;
        bool finishing = false;  // o bloco atual é o último
        int left = 0;
        int16_t samples[28];
        int32_t history[2] = {};
        Resampler resampler;
    };
    struct Stream {
        const uint8_t* buffer = nullptr;
        int32_t size = 0, written = 0, read = 0, played = 0, volume = 0, target = 0x3FFF, scale = 0x100;
        bool playing = false;
        struct Piece { int32_t left; bool stereo, restartsCount; };
        std::vector<Piece> pieces;
        std::array<uint8_t, 0x800> now{}, after{};  // o pedaço que toca e o que vem depois dele
        int32_t length = 0;                          // bytes por lado
        int32_t at = 0;                              // o próximo bloco de `now`
        int left = 0;
        int16_t samples[2][28] = {};
        int32_t history[2][2] = {};
        Resampler resampler[2];
        int32_t next[2] = {};
    };
    struct Clip {
        int rate = 0;
        float volume = 1;
        uint64_t clock = 0, dropped = 0;  // dropped: amostras já tocadas que saíram de `samples`
        std::vector<int16_t> samples;     // estéreo
    };
    Voice& at(int core, int voice) { return voices_[core][voice]; }
    int32_t nextSample(Voice& voice, uint32_t& ended, uint32_t bit);
    void advance(Stream& stream);
    void advanceVolumes();

    std::vector<uint8_t> memory_;
    Voice voices_[kCores][kVoices];
    uint32_t ended_[kCores] = {};
    int32_t master_[kCores][2] = {};
    Stream streams_[kStreams];
    int32_t levels_[kStreams] = {0x100, 0x100, 0x100};
    Clip clips_[kClips];
    bool stereo_ = true, paused_ = false;
    int untilVolumes_ = 0;
};

}  // namespace jlh::audio
