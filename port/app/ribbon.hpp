// Os rastros (FUN_0018f598) numa imagem mais larga que 4:3. O programa deles na VU1 abre cada ponto em dois, para os lados do caminho, com a proporção
// dos pixels de 4:3 fixa. Aqui o pacote pronto tem a abertura refeita: na mesma largura, perpendicular ao caminho como ele aparece na tela.
#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>

namespace jlh::app {

// `packet` tem `length` quadwords; `across` é port_across. Só mexe nas primitivas com dois pares de UV e XYZF2 por volta.
inline void widenRibbon(uint8_t* packet, int length, float across) {
    for (int at = 0; at < length;) {
        uint64_t tag[2];
        std::memcpy(tag, packet + 16 * at++, 16);
        const int loops = tag[0] & 0x7FFF, registers = tag[0] >> 60 ? static_cast<int>(tag[0] >> 60) : 16;
        if (tag[0] >> 58 & 3) return;  // o jogo só manda PACKED aqui
        const bool points = registers == 4 && (tag[1] & 0xFFFF) == 0x4343;
        for (int i = 0; i < loops && at + registers <= length; ++i, at += registers) {
            if (!points) continue;
            // Floats de expoente fixo: os bits são a posição em 1/16 de pixel.
            int32_t a[2], b[2];
            std::memcpy(a, packet + 16 * (at + 1), 8), std::memcpy(b, packet + 16 * (at + 3), 8);
            const float x = (a[0] - b[0]) / 4.0f, y = (a[1] - b[1]) / 2.0f, turned = y / across, size = std::sqrt(x * x + y * y), now = std::sqrt(x * x + turned * turned);
            if (now == 0) continue;
            const float open[2] = {2 * across * x * size / now, turned * size / now};
            for (int k = 0; k < 2; ++k) {
                const float middle = (a[k] - b[k]) / 2.0f;
                const int32_t change = static_cast<int32_t>(std::lround(open[k] - middle));
                a[k] += change, b[k] -= change;
            }
            std::memcpy(packet + 16 * (at + 1), a, 8), std::memcpy(packet + 16 * (at + 3), b, 8);
        }
    }
}

}  // namespace jlh::app
