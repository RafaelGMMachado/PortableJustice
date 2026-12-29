// O formato das amostras, a interpolação e os volumes seguem a documentação pública do chip (psx-spx); o consumo das músicas, o módulo de som
// do próprio jogo (HELLO.IRX).
#include "mixer.hpp"

#include <algorithm>
#include <cstring>

namespace jlh::audio {
namespace {

constexpr int16_t kGauss[512] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 3, 3,
    3, 4, 4, 5, 5, 6, 7, 7, 8, 9, 9, 10, 11, 12, 13, 14,
    15, 16, 17, 18, 19, 21, 22, 24, 25, 27, 28, 30, 32, 33, 35, 37,
    39, 41, 44, 46, 48, 51, 53, 56, 58, 61, 64, 67, 70, 73, 77, 80,
    84, 87, 91, 95, 99, 103, 107, 111, 116, 120, 125, 130, 135, 140, 145, 150,
    156, 161, 167, 173, 179, 186, 192, 199, 205, 212, 219, 227, 234, 242, 250, 257,
    266, 274, 283, 291, 300, 309, 319, 328, 338, 348, 358, 369, 379, 390, 401, 412,
    424, 436, 448, 460, 473, 485, 498, 512, 525, 539, 553, 567, 582, 597, 612, 627,
    643, 659, 675, 692, 708, 726, 743, 761, 779, 797, 816, 835, 854, 874, 894, 914,
    935, 956, 977, 999, 1020, 1043, 1066, 1089, 1112, 1136, 1160, 1184, 1209, 1234, 1260, 1286,
    1312, 1339, 1366, 1394, 1422, 1450, 1479, 1508, 1537, 1567, 1598, 1628, 1660, 1691, 1723, 1756,
    1789, 1822, 1856, 1890, 1924, 1959, 1995, 2031, 2067, 2104, 2141, 2179, 2217, 2256, 2295, 2334,
    2374, 2415, 2456, 2497, 2539, 2582, 2624, 2668, 2712, 2756, 2801, 2846, 2892, 2938, 2985, 3032,
    3079, 3128, 3176, 3225, 3275, 3325, 3376, 3427, 3479, 3531, 3584, 3637, 3691, 3745, 3799, 3855,
    3910, 3967, 4023, 4081, 4138, 4197, 4255, 4315, 4374, 4435, 4495, 4557, 4619, 4681, 4744, 4807,
    4871, 4935, 5000, 5065, 5131, 5197, 5264, 5332, 5399, 5468, 5536, 5606, 5676, 5746, 5817, 5888,
    5959, 6032, 6104, 6177, 6251, 6325, 6400, 6475, 6550, 6626, 6702, 6779, 6856, 6934, 7012, 7091,
    7170, 7249, 7329, 7409, 7490, 7571, 7653, 7735, 7817, 7900, 7983, 8066, 8150, 8234, 8319, 8404,
    8489, 8575, 8661, 8748, 8834, 8922, 9009, 9097, 9185, 9273, 9362, 9451, 9541, 9630, 9720, 9811,
    9901, 9992, 10083, 10174, 10266, 10358, 10450, 10542, 10635, 10727, 10820, 10913, 11007, 11100, 11194, 11288,
    11382, 11476, 11571, 11665, 11760, 11855, 11950, 12045, 12140, 12236, 12331, 12427, 12522, 12618, 12714, 12809,
    12905, 13001, 13097, 13193, 13289, 13385, 13481, 13577, 13673, 13769, 13865, 13961, 14056, 14152, 14248, 14343,
    14439, 14534, 14630, 14725, 14820, 14915, 15010, 15104, 15199, 15293, 15387, 15481, 15575, 15669, 15762, 15855,
    15948, 16041, 16133, 16226, 16317, 16409, 16500, 16592, 16682, 16773, 16863, 16953, 17042, 17131, 17220, 17308,
    17396, 17484, 17571, 17658, 17744, 17830, 17916, 18001, 18086, 18170, 18254, 18337, 18420, 18502, 18584, 18665,
    18746, 18826, 18905, 18985, 19063, 19141, 19219, 19295, 19372, 19447, 19522, 19597, 19671, 19744, 19816, 19888,
    19959, 20030, 20100, 20169, 20238, 20306, 20373, 20439, 20505, 20570, 20634, 20698, 20760, 20822, 20884, 20944,
    21004, 21063, 21121, 21178, 21235, 21290, 21345, 21399, 21452, 21505, 21556, 21607, 21657, 21706, 21754, 21801,
    21848, 21893, 21938, 21982, 22025, 22066, 22107, 22148, 22187, 22225, 22262, 22299, 22334, 22369, 22402, 22435,
    22467, 22498, 22527, 22556, 22584, 22611, 22637, 22662, 22686, 22709, 22731, 22752, 22772, 22791, 22809, 22826,
    22842, 22857, 22872, 22885, 22897, 22908, 22918, 22927, 22935, 22942, 22948, 22953, 22957, 22960, 22962, 22963,
};

constexpr int kStreamPitch = 0x7FE;       // as músicas são de 24 kHz
constexpr int kVolumePeriod = 288;        // o volume delas anda a cada 6 ms
constexpr int32_t kChunk = 0x800, kHalf = 0x400;

int32_t clamp16(int32_t value) { return std::clamp(value, -0x8000, 0x7FFF); }

}  // namespace

void decodeBlock(const uint8_t* block, int16_t* out, int32_t (&history)[2]) {
    static constexpr int32_t kNear[] = {0, 60, 115, 98, 122}, kFar[] = {0, 0, -52, -55, -60};
    const int shift = (block[0] & 15) > 12 ? 9 : block[0] & 15, filter = std::min(block[0] >> 4 & 7, 4);
    for (int i = 0; i < 28; ++i) {
        const int32_t nibble = block[2 + i / 2] >> (i & 1) * 4 & 15;
        const int32_t raw = static_cast<int16_t>(nibble << 12) >> shift;
        const int32_t sample = clamp16(raw + ((history[0] * kNear[filter] + history[1] * kFar[filter] + 32) >> 6));
        history[1] = history[0], history[0] = sample;
        out[i] = static_cast<int16_t>(sample);
    }
}

int32_t Resampler::value() const {
    const uint32_t i = position_ >> 4 & 0xFF;
    return (kGauss[0xFF - i] * last_[0] >> 15) + (kGauss[0x1FF - i] * last_[1] >> 15) + (kGauss[0x100 + i] * last_[2] >> 15) + (kGauss[i] * last_[3] >> 15);
}

void Mixer::keyOn(int core, uint32_t voices) {
    for (int i = 0; i < kVoices; ++i) {
        if (!(voices >> i & 1)) continue;
        Voice& v = at(core, i);
        v.next = v.start & ~15u, v.level = 0, v.state = Voice::kOn, v.finishing = false, v.left = 0;
        v.history[0] = v.history[1] = 0;
        v.resampler.reset();
        ended_[core] &= ~(1u << i);
    }
}

void Mixer::keyOff(int core, uint32_t voices) {
    for (int i = 0; i < kVoices; ++i)
        if (voices >> i & 1 && at(core, i).state == Voice::kOn) at(core, i).state = Voice::kRelease;
}

void Mixer::upload(uint32_t address, const uint8_t* data, size_t size) {
    if (address < kMemory) std::memcpy(&memory_[address], data, std::min<size_t>(size, kMemory - address));
}

int32_t Mixer::nextSample(Voice& v, uint32_t& ended, uint32_t bit) {
    if (!v.left) {
        if (v.finishing) {
            v.state = Voice::kOff, v.level = 0;
            return 0;
        }
        const uint8_t* const block = &memory_[v.next % kMemory];
        const uint8_t flags = block[1];  // 1: último, 2: repete, 4: a repetição começa aqui
        decodeBlock(block, v.samples, v.history);
        v.left = 28;
        if (flags & 4) v.loop = v.next;
        v.next += 16;
        if (flags & 1) v.next = v.loop & ~15u, ended |= bit, v.finishing = !(flags & 2);
    }
    return v.samples[28 - v.left--];
}

void Mixer::openStream(int stream, const uint8_t* buffer, uint32_t size) {
    Stream& s = streams_[stream];
    s = Stream{};
    s.buffer = buffer, s.size = static_cast<int32_t>(size);
    s.length = stream == 1 ? kChunk : kHalf;  // a do meio tem um lado só
    s.at = s.length;
}

void Mixer::queueStream(int stream, int32_t size, bool stereo, bool restartsCount) {
    Stream& s = streams_[stream];
    if (!s.size) return;
    s.written = (s.written + size) % s.size;
    s.pieces.push_back({size, stereo, restartsCount});
}

void Mixer::stopStream(int stream) {
    Stream& s = streams_[stream];
    if (!s.size) return;
    s.written = (s.written + 0x7FF) & ~0x7FF;
    s.read = s.written % s.size;
    s.played = 0;
    s.pieces.clear();
}

void Mixer::setStreamScales(bool stereo, const int32_t (&scales)[kStreams]) {
    stereo_ = stereo;
    for (int i = 0; i < kStreams; ++i) streams_[i].scale = scales[i];
}

void Mixer::resumeStream(int stream, const Status& at, int32_t target) {
    Stream& s = streams_[stream];
    s.written = at.written, s.read = at.read, s.volume = at.volume, s.played = at.played, s.target = target;
}

Mixer::Status Mixer::status(int stream) const {
    const Stream& s = streams_[stream];
    return {s.written, s.read, s.volume, s.played};
}

// O pedaço que toca acabou: entra o seguinte, e outro é buscado no buffer do jogo.
void Mixer::advance(Stream& s) {
    s.now = s.after;
    s.at = 0;
    const bool twoSided = s.length == kHalf, shared = twoSided && !s.pieces.empty() && !s.pieces[0].stereo;
    const int32_t used = shared ? kHalf : kChunk, available = s.size ? (s.written - s.read + s.size) % s.size : 0;
    s.playing = available >= used && !s.pieces.empty();
    if (!s.playing) {
        s.after.fill(0);
        return;
    }
    std::memcpy(s.after.data(), s.buffer + s.read, static_cast<size_t>(std::min(used, s.size - s.read)));
    if (shared) std::memcpy(s.after.data() + kHalf, s.after.data(), kHalf);
    Stream::Piece& piece = s.pieces[0];
    if (piece.restartsCount) s.played = 0, piece.restartsCount = false;
    s.read = (s.read + used) % s.size;
    s.played += used;
    piece.left -= used;
    if (piece.left <= 0) s.pieces.erase(s.pieces.begin());
}

void Mixer::advanceVolumes() {
    for (int i = 0; i < kStreams; ++i) {
        Stream& s = streams_[i];
        if (s.volume > s.target) s.volume = std::max(s.volume - 0x20, s.target);
        else if (s.volume < s.target) s.volume = std::min(s.volume + (i ? 0xC0 : 0x40), s.target);
    }
}

void Mixer::pushClip(int clip, const int16_t* samples, size_t frames, int channels) {
    Clip& c = clips_[clip];
    const uint64_t played = c.clock * static_cast<uint64_t>(c.rate) / kRate;
    if (played > c.dropped + kRate) {  // de segundo em segundo, esquece o que já tocou
        const size_t gone = std::min(static_cast<size_t>(played - c.dropped), c.samples.size() / 2);
        c.samples.erase(c.samples.begin(), c.samples.begin() + static_cast<std::ptrdiff_t>(2 * gone));
        c.dropped += gone;
    }
    for (size_t i = 0; i < frames; ++i, samples += channels) c.samples.push_back(samples[0]), c.samples.push_back(samples[channels - 1]);
}

bool Mixer::clipEnded(int clip) const {
    const Clip& c = clips_[clip];
    return c.clock * static_cast<uint64_t>(c.rate) / kRate >= c.dropped + c.samples.size() / 2;
}

void Mixer::render(size_t frames, int16_t* out) {
    for (; frames; --frames, out += 2) {
        if (!untilVolumes_--) untilVolumes_ = kVolumePeriod - 1, advanceVolumes();
        int32_t sum[kCores][2] = {};
        for (int core = 0; core < kCores; ++core)
            for (int i = 0; i < kVoices; ++i) {
                Voice& v = voices_[core][i];
                if (v.state == Voice::kOff) continue;
                // O envelope do jogo é sempre o mesmo: sobe e desce o mais rápido possível.
                if (v.state == Voice::kOn) v.level = std::min(v.level + 0x3800, 0x7FFF);
                else if ((v.level -= 0x4000) <= 0) { v.state = Voice::kOff, v.level = 0; continue; }
                const int32_t sample = v.resampler.step(static_cast<uint32_t>(v.pitch), [&] { return nextSample(v, ended_[core], 1u << i); }) * v.level >> 15;
                for (int side = 0; side < 2; ++side) sum[core][side] += sample * (v.volume[side] * 2) >> 15;
            }
        for (int i = 0; i < kStreams; ++i) {
            Stream& s = streams_[i];
            if (!s.size || paused_) continue;
            const bool twoSided = s.length == kHalf;
            const int32_t volume = (static_cast<int16_t>(s.volume * s.scale >> 8) * levels_[i] >> 8) * 2;
            // Os dois lados andam juntos: o bloco é aberto uma vez para os dois.
            for (int side = 0; side < (twoSided ? 2 : 1); ++side) {
                const auto next = [&] {
                    if (side == 0) {
                        if (!s.left) {
                            if (s.at >= s.length) advance(s);
                            decodeBlock(s.now.data() + s.at, s.samples[0], s.history[0]);
                            if (twoSided) decodeBlock(s.now.data() + kHalf + s.at, s.samples[1], s.history[1]);
                            s.at += 16, s.left = 28;
                        }
                        s.next[0] = s.samples[0][28 - s.left], s.next[1] = s.samples[1][28 - s.left];
                        --s.left;
                    }
                    return s.next[side];
                };
                const int32_t sample = s.resampler[side].step(kStreamPitch, next) * volume >> 15;
                if (!twoSided || !stereo_) sum[1][0] += sample, sum[1][1] += sample;
                else sum[1][side] += sample;
            }
        }
        for (int side = 0; side < 2; ++side) {
            const int32_t first = clamp16(sum[0][side]) * (master_[0][side] * 2) >> 15;
            int32_t sample = clamp16(sum[1][side] + (first * 0x7FFF >> 15)) * (master_[1][side] * 2) >> 15;
            for (const Clip& c : clips_) {
                if (!c.rate) continue;
                const uint64_t at = c.clock * static_cast<uint64_t>(c.rate), index = at / kRate - c.dropped;
                if (at / kRate < c.dropped || 2 * index + 2 >= c.samples.size()) continue;
                const float from = c.samples[2 * index + static_cast<size_t>(side)], to = c.samples[2 * index + 2 + static_cast<size_t>(side)];
                sample += static_cast<int32_t>((from + (to - from) * static_cast<float>(at % kRate) / kRate) * c.volume);
            }
            out[side] = static_cast<int16_t>(clamp16(sample));
        }
        for (Clip& c : clips_) c.clock += c.rate != 0;
    }
}

}  // namespace jlh::audio
