// O UNPACK da VIF1: espalha os dados da lista na memória da VU1, convertendo para 32 bits. Separado de dma.cpp para o teste.
#pragma once

#include <cstdint>
#include <cstring>
#include <smmintrin.h>

namespace jlh::app {

struct VifState {
    uint32_t cl = 1, wl = 1, mode = 0, mask = 0;  // CYCLE, MODE, MASK
    uint32_t row[4] = {}, col[4] = {};
};

// `code`: o comando. `from`..`end`: os dados dele. `address`: o destino, em quadwords.
__attribute__((target("sse4.1"))) inline void vifUnpack(VifState& vif, uint32_t code, uint32_t address, const uint8_t* from, const uint8_t* end, uint32_t* memory) {
    const uint32_t size = code >> 24 & 3, count = (code >> 26 & 3) + 1, amount = (code >> 16 & 0xFF) ? code >> 16 & 0xFF : 256;
    const bool masked = code >> 28 & 1, isUnsigned = code >> 14 & 1;
    const uint32_t bytes = 4 >> size, cl = vif.cl, wl = vif.wl;
    uint32_t written = 0, cycle = 0;
    alignas(16) uint8_t last[32] = {};
    if (!masked && vif.mode <= 1 && wl <= cl && size != 3) {  // o comum: só converte e, no modo 1, soma a linha; o resto dos casos, no laço geral
        const __m128i spread = count == 1   ? _mm_setr_epi8(0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3)
                               : count == 2 ? _mm_setr_epi8(0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 2, 3, 4, 5, 6, 7)
                                            : _mm_setr_epi8(0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);
        const __m128i row = vif.mode ? _mm_loadu_si128(reinterpret_cast<const __m128i*>(vif.row)) : _mm_setzero_si128();
        const uint32_t step = bytes * count;
        const auto copy = [&](auto convert) __attribute__((target("sse4.1"), always_inline)) {
            const auto some = [&](uint32_t until) __attribute__((target("sse4.1"), always_inline)) {
                for (; written < until; ++written, from += step) {
                    const __m128i value = _mm_shuffle_epi8(convert(_mm_loadu_si128(reinterpret_cast<const __m128i*>(from))), spread);
                    _mm_store_si128(reinterpret_cast<__m128i*>(memory + 4 * (address & 0x3FF)), _mm_add_epi32(value, row));
                    ++address;
                    if (++cycle >= wl) address += cl - wl, cycle = 0;
                }
            };
            // Cada leitura é de 16 bytes. As que passariam do fim saem de uma cópia seguida de zeros, que é o que o laço geral lê lá.
            const size_t left = static_cast<size_t>(end - from);
            const uint32_t whole = left < 16 ? 0 : static_cast<uint32_t>((left - 16) / step + 1);
            some(whole < amount ? whole : amount);
            if (written == amount) return;
            const size_t rest = static_cast<size_t>(end - from);
            std::memcpy(last, from, rest);
            from = last;
            const uint32_t final = written + static_cast<uint32_t>((rest + step - 1) / step);
            some(final < amount ? final : amount);
            from = end;
        };
        if (size == 0) copy([](__m128i v) __attribute__((target("sse4.1"), always_inline)) { return v; });
        else if (size == 1) isUnsigned ? copy([](__m128i v) __attribute__((target("sse4.1"), always_inline)) { return _mm_cvtepu16_epi32(v); })
                                       : copy([](__m128i v) __attribute__((target("sse4.1"), always_inline)) { return _mm_cvtepi16_epi32(v); });
        else isUnsigned ? copy([](__m128i v) __attribute__((target("sse4.1"), always_inline)) { return _mm_cvtepu8_epi32(v); })
                        : copy([](__m128i v) __attribute__((target("sse4.1"), always_inline)) { return _mm_cvtepi8_epi32(v); });
    }
    const auto element = [&](const uint8_t* p) -> uint32_t {
        if (p + bytes > end) return 0;
        if (bytes == 4) return *reinterpret_cast<const uint32_t*>(p);
        if (bytes == 2) return isUnsigned ? *reinterpret_cast<const uint16_t*>(p) : *reinterpret_cast<const int16_t*>(p);
        return isUnsigned ? *p : *reinterpret_cast<const int8_t*>(p);
    };
    for (; written < amount; ++written) {
        uint32_t v[4] = {};
        const bool reads = wl <= cl || cycle < cl;
        if (reads && size == 3 && count == 4) {  // V4-5
            const uint32_t c = *reinterpret_cast<const uint16_t*>(from);
            v[0] = (c & 31) << 3, v[1] = (c >> 5 & 31) << 3, v[2] = (c >> 10 & 31) << 3, v[3] = (c >> 15) << 7;
            from += 2;
        } else if (reads) {
            // S repete o valor; V2 repete o par; o W do V3 é o elemento seguinte (os dois últimos: HIPÓTESE, o manual não define).
            for (uint32_t i = 0; i < 4; ++i) v[i] = element(from + bytes * (count == 1 ? 0 : count == 2 ? i & 1 : i));
            from += bytes * count;
        }
        uint32_t* to = memory + 4 * (address & 0x3FF);
        for (uint32_t i = 0; i < 4; ++i) {
            const uint32_t how = masked ? vif.mask >> (8 * (cycle < 3 ? cycle : 3) + 2 * i) & 3 : 0;
            if (how == 3) continue;
            if (how == 1) { to[i] = vif.row[i]; continue; }
            if (how == 2) { to[i] = vif.col[cycle < 3 ? cycle : 3]; continue; }
            if (!reads) continue;
            uint32_t value = v[i];
            if (vif.mode && !(size == 3 && count == 4)) {
                value += vif.row[i];
                if (vif.mode == 2) vif.row[i] = value;
            }
            to[i] = value;
        }
        ++address, ++cycle;
        if (cycle >= wl) {
            if (wl < cl) address += cl - wl;
            cycle = 0;
        }
    }
}

}  // namespace jlh::app
