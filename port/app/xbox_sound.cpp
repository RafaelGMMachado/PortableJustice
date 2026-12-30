// Os sons do Xbox no formato do PS2. Os dois guardam 4 bits por amostra, cada um com a sua conta: o som é aberto e comprimido de novo.
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstring>
#include <numbers>
#include <thread>

#include "ps2_files.hpp"
#include "xbox.hpp"

namespace jlh::app {

using namespace ps2;

namespace {

constexpr int kSamples = 28;  // de cada bloco do PS2
constexpr int kSteps[] = {7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337,
    371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630,
    9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767};
constexpr int kMoves[] = {-1, -1, -1, -1, 2, 4, 6, 8};
constexpr int kNear[] = {0, 60, 115, 98, 122}, kFar[] = {0, 0, -52, -55, -60};

int clamp16(int value) { return std::clamp(value, -32768, 32767); }

using Block = std::array<uint8_t, 16>;

struct Attempt { Block block{}; int history[2]; double error = 0; };

Attempt attempt(const int16_t* in, const int (&history)[2], int filter, int shift) {
    Attempt out{.history = {history[0], history[1]}};
    out.block[0] = static_cast<uint8_t>(filter << 4 | shift);
    for (int i = 0; i < kSamples; ++i) {
        const int guess = (out.history[0] * kNear[filter] + out.history[1] * kFar[filter] + 32) >> 6;
        const int step = 1 << (12 - shift), nibble = std::clamp(static_cast<int>(std::lrint(double(in[i] - guess) / step)), -8, 7);
        const int sample = clamp16(guess + nibble * step);
        out.history[1] = out.history[0], out.history[0] = sample;
        out.error += double(sample - in[i]) * (sample - in[i]);
        out.block[2 + i / 2] |= static_cast<uint8_t>((nibble & 15) << (i & 1) * 4);
    }
    return out;
}

// De 22.050 para 24.000 amostras por segundo: 160 saem de cada 147.
std::vector<int16_t> faster(const std::vector<int16_t>& in) {
    constexpr int kOut = 160, kIn = 147, kReach = 12;
    static const auto weights = [] {
        std::array<std::array<float, 2 * kReach>, kOut> all;
        for (int phase = 0; phase < kOut; ++phase) {
            double sum = 0, row[2 * kReach];
            for (int i = 0; i < 2 * kReach; ++i) {
                const double x = i - kReach + 1 - double(phase) / kOut, turn = std::numbers::pi * x;
                sum += row[i] = (x ? std::sin(turn) / turn : 1) * (0.5 + 0.5 * std::cos(turn / kReach));
            }
            for (int i = 0; i < 2 * kReach; ++i) all[phase][i] = static_cast<float>(row[i] / sum);
        }
        return all;
    }();
    std::vector<int16_t> out(in.size() * kOut / kIn);
    for (size_t i = 0; i < out.size(); ++i) {
        const auto at = static_cast<ptrdiff_t>(uint64_t{i} * kIn / kOut) - kReach + 1;
        const auto& row = weights[uint64_t{i} * kIn % kOut];
        float sum = 0;
        for (int k = 0; k < 2 * kReach; ++k)
            if (at + k >= 0 && at + k < static_cast<ptrdiff_t>(in.size())) sum += row[k] * in[at + k];
        out[i] = static_cast<int16_t>(clamp16(static_cast<int>(std::lrint(sum))));
    }
    return out;
}

constexpr size_t kSector = 0x800, kRecord = 80;  // na lista: nome, tamanho em 60, lugar em 64, taxa em 68, 1 em 72 se é estéreo

// Uma fala (mono), uma música ("env_", estéreo) ou um som ambiente ("amb_", que no PS2 é mono e aqui é estéreo e mais lento).
Bytes streamFromXbox(const uint8_t* in, size_t size, bool music, bool ambient) {
    const int sides = music || ambient ? 2 : 1;
    const size_t block = size_t{36} * sides;
    size -= size % block;
    while (size && std::all_of(in + size - block, in + size, [](uint8_t byte) { return !byte; })) size -= block;  // o que falta para encher o setor
    std::vector<int16_t> side[2];
    for (int i = 0; i < sides; ++i) side[i] = samplesFromXbox(in, size, sides, i);
    if (ambient) {
        for (size_t i = 0; i < side[0].size(); ++i) side[0][i] = static_cast<int16_t>((side[0][i] + side[1][i]) >> 1);
        side[0] = faster(side[0]);
    }
    const auto packed = [](const std::vector<int16_t>& samples) {
        Bytes all(16);  // começa com um bloco vazio
        append(all, Ps2Sound().add(samples));
        return all;
    };
    Bytes out = packed(side[0]);
    if (music) {  // 1 KB de cada lado por vez
        const Bytes left = std::move(out), right = packed(side[1]);
        constexpr size_t kHalf = kSector / 2;
        out.assign((left.size() + kHalf - 1) / kHalf * kSector, 0);
        for (size_t at = 0; at < left.size(); at += kHalf) {
            const size_t count = std::min(kHalf, left.size() - at);
            std::copy_n(&left[at], count, &out[2 * at]), std::copy_n(&right[at], count, &out[2 * at + kHalf]);
        }
    }
    align(out, kSector);
    return out;
}

}  // namespace

std::vector<int16_t> samplesFromXbox(const uint8_t* in, size_t size, int channels, int channel) {
    std::vector<int16_t> out;
    const size_t block = size_t{36} * channels;
    out.reserve(size / block * 64);
    for (const uint8_t* const end = in + size / block * block; in != end; in += block) {
        int sample, index = std::min<int>(in[4 * channel + 2], 88);
        sample = static_cast<int16_t>(in[4 * channel] | in[4 * channel + 1] << 8);
        for (int i = 0; i < 64; ++i) {  // oito amostras de cada lado por vez
            const int nibble = in[4 * channels * (1 + i / 8) + 4 * channel + i % 8 / 2] >> (i & 1) * 4 & 15, step = kSteps[index];
            const int move = (step >> 3) + (nibble & 1 ? step >> 2 : 0) + (nibble & 2 ? step >> 1 : 0) + (nibble & 4 ? step : 0);
            sample = clamp16(nibble & 8 ? sample - move : sample + move);
            index = std::clamp(index + kMoves[nibble & 7], 0, 88);
            out.push_back(static_cast<int16_t>(sample));
        }
    }
    return out;
}

Bytes Ps2Sound::add(const std::vector<int16_t>& samples) {
    Bytes out;
    out.reserve((samples.size() + kSamples - 1) / kSamples * 16);
    for (size_t at = 0; at < samples.size(); at += kSamples) {
        int16_t in[kSamples] = {};
        std::copy_n(samples.begin() + at, std::min<size_t>(kSamples, samples.size() - at), in);
        Attempt best;
        best.error = INFINITY;
        for (int filter = 0; filter < 5; ++filter) {
            int most = 0, last[2] = {history_[0], history_[1]};  // o maior passo que este filtro pede
            for (const int16_t sample : in) {
                most = std::max(most, std::abs(sample - ((last[0] * kNear[filter] + last[1] * kFar[filter] + 32) >> 6)));
                last[1] = last[0], last[0] = sample;
            }
            int shift = 12;
            while (shift && most > 7 << (12 - shift)) --shift;
            for (int s = std::max(shift - 1, 0); s <= std::min(shift + 1, 12); ++s)
                if (const Attempt now = attempt(in, history_, filter, s); now.error < best.error) best = now;
        }
        history_[0] = best.history[0], history_[1] = best.history[1];
        out.insert(out.end(), best.block.begin(), best.block.end());
    }
    return out;
}

Bytes soundFromXbox(const Bytes& in, const std::string& name) {
    if (get<uint32_t>(in, 0) != 0x46464952 || get<uint16_t>(in, 20) != 0x69 || get<uint16_t>(in, 22) != 1 || get<uint16_t>(in, 32) != 36 || get<uint32_t>(in, 36 + 4) != 0x61746164) bad("unknown sound");
    const uint32_t rate = get<uint32_t>(in, 24), size = get<uint32_t>(in, 44);
    if (in.size() < size_t{48} + size) bad("sound cut short");
    std::vector<int16_t> samples = samplesFromXbox(in.data() + 48, size, 1, 0);

    Bytes body(16);  // começa com um bloco vazio
    Ps2Sound sound;
    const Bytes blocks = sound.add(samples);
    body.insert(body.end(), blocks.begin(), blocks.end());
    if (name == "gen_bost_loop.vag") {  // o único que repete; no Xbox isso não está no arquivo
        for (size_t at = 16; at < body.size(); at += 16) body[at + 1] = 2;
        body[17] = 6, body[body.size() - 15] = 3;
    } else {
        body[body.size() - 15] = 1;
        body.insert(body.end(), {0x0C, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0});
    }
    Bytes out(48);
    const auto big = [&](size_t at, uint32_t value) { for (int i = 0; i < 4; ++i) out[at + i] = static_cast<uint8_t>(value >> (24 - 8 * i)); };
    std::memcpy(out.data(), "VAGp", 4);
    big(4, 0x20), big(12, static_cast<uint32_t>(body.size())), big(16, rate);
    std::memcpy(out.data() + 32, name.data(), std::min<size_t>(name.size() - 4, 16));
    out.insert(out.end(), body.begin(), body.end());
    return out;
}

Bytes streamsFromXbox(const Bytes& in, Bytes& list) {
    const size_t count = list.size() / kRecord;
    std::vector<Bytes> parts(count);
    for (size_t i = 0; i < count; ++i)
        if (list[i * kRecord] && size_t{get<uint32_t>(list, i * kRecord + 64)} + get<uint32_t>(list, i * kRecord + 60) > in.size()) bad("sounds cut short");
    std::atomic<size_t> next = 0;
    {
        std::vector<std::jthread> workers;
        for (unsigned i = std::clamp(std::thread::hardware_concurrency(), 1u, 8u); i--;)
            workers.emplace_back([&] {
                for (size_t at; (at = next++) < count;) {
                    const uint8_t* const record = &list[at * kRecord];
                    const auto starts = [&](const char* with) { return !std::memcmp(record, with, 4); };
                    uint32_t place[2];
                    std::memcpy(place, record + 60, sizeof place);
                    if (*record) parts[at] = streamFromXbox(in.data() + place[1], place[0], starts("env_"), starts("amb_"));
                }
            });
    }
    Bytes out;
    for (size_t i = 0; i < count; ++i) {
        const size_t at = i * kRecord;
        set(list, at + 60, static_cast<uint32_t>(parts[i].size())), set(list, at + 64, static_cast<uint32_t>(out.size()));
        if (list[at]) set<uint32_t>(list, at + 68, 24000);
        if (!std::memcmp(&list[at], "env_", 4)) list[at + 72] |= 1;
        append(out, parts[i]);
        parts[i] = {};
    }
    return out;
}

}  // namespace jlh::app
