// Um defeito do original que o port conserta: as imagens da HUD liam uma linha além do fim. FUN_001af5f0 soma um quarto de texel às coordenadas, e a
// última linha cai na sobra da textura (o fundo das caixas de texto tem 48 x 48 numa textura de 64 x 64, e a sobra dele é amarela). Aqui cada imagem
// só lê o que é dela; o resto da conta é o do original (decomp/src/FUN_001af5f0.c), que os testes contra o console continuam usando.
#include "../../decomp/include/function_names.h"
#include <algorithm>
#include <cstdint>

namespace {

struct Packet {
    uint64_t* at;
};
struct Image {
    int16_t width, height;
};
enum : uint64_t { kUv = 3, kXyz2 = 5, kClamp = 8, kScanmsk = 0x22 };

void add(Packet* packet, uint64_t value, uint64_t name) {
    *packet->at++ = value;
    *packet->at++ = name;
}

// CLAMP_1: `mode` 1 limita pela textura, como o jogo deixa; 2, pelos texels dados.
void limit(Packet* packet, uint64_t mode, uint64_t u1, uint64_t v0, uint64_t v1) {
    add(packet, mode | mode << 2 | u1 << 14 | v0 << 24 | v1 << 34, kClamp);
}

// Da linha `first` da textura em diante estão as linhas de um campo; as coordenadas estão em 1/16 de texel.
void sprite(Packet* packet, const Image* image, int32_t x, int32_t y, int32_t across, int32_t width, int32_t first, int32_t rows, int32_t u0, int32_t v0, int32_t u1, int32_t v1) {
    limit(packet, 2, std::max(image->width - 1, 0), first, std::max(first + rows - 1, first));
    add(packet, static_cast<uint32_t>(u0 | v0 << 16), kUv);
    add(packet, static_cast<uint32_t>(x | y << 16) | uint64_t{10} << 32, kXyz2);
    add(packet, static_cast<uint32_t>(u1 | v1 << 16), kUv);
    add(packet, static_cast<uint32_t>((x + width * across) | (y + image->height * 16) << 16) | uint64_t{10} << 32, kXyz2);
    limit(packet, 1, image->width, 0, image->height);
}

}  // namespace

extern "C" {

// Na janela, e com mais pixels que o console, a HUD sai com as linhas dos dois campos: o jogo já sabe fazer isso, mas só usa quando cai para 30
// quadros por segundo. Fora destas funções a variável dele continua como está. A origem da imagem também fica parada (FUN_00146e50, em system.cpp).
int32_t port_hud_both = 0;
int32_t port_waves_limit = 0;
int32_t port_heat = 1;  // ripples.c

int32_t port_figure_shift = 0;  // hud_wide.c: a figura fora dos 640 pontos do console

// hud_wide.c: o trecho em que a figura aparece, em pontos da HUD. A figura é cortada aqui, e não por um retângulo da tela: assim a borda dela cai no
// mesmo lugar que a da peça ao lado, sem um risco entre as duas.
int32_t port_cut = 0, port_cut_left = 0, port_cut_right = 0;

extern int32_t D_003F7334;  // os dois campos de uma vez
extern int8_t D_003F7374;   // um campo por quadro
int32_t FUN_00147e10();     // quadro atual
int32_t port_field() { return port_hud_both ? 1 : FUN_00147e10(); }  // o campo, para o corte das figuras: sem entrelaçamento, o do modo de 30
void port_text(int32_t x, int32_t y, const uint16_t* text, int32_t length);  // text.c: a do jogo
void port_text_both(int32_t x, int32_t y, const uint16_t* text, int32_t length);

void sprite_append(Packet* packet, const Image* image, int32_t x, int32_t y, int32_t u0, int32_t v0, int32_t u1, int32_t v1) {
    x += port_figure_shift;
    int32_t width = image->width;
    if (port_cut) {
        const int32_t left = std::max(port_cut_left - x, 0), right = std::max(x + width - port_cut_right, 0), step = u1 < u0 ? -1 : 1;
        if (left + right >= width) return;
        x += left, width -= left + right, u0 += step * left, u1 -= step * right;
    }
    const int32_t half = image->height >> 1, rest = image->height - half;
    y = y * 16 + 0x7200;
    if (D_003F7334 || (port_hud_both && D_003F7374)) {
        x = x * 32 + 0x5800;
        const bool odd = (y & 0x10) != 0;
        add(packet, odd ? 2 : 3, kScanmsk);
        sprite(packet, image, x, y, 32, width, 0, rest, u0 * 16 + 4, v0 * 8 + 4, u1 * 16 + 4, v1 * 8 + 4);
        add(packet, odd ? 3 : 2, kScanmsk);
        sprite(packet, image, x, y, 32, width, half, rest, u0 * 16 + 4, half * 16 + v0 * 8, u1 * 16 + 4, half * 16 + v1 * 8);
        add(packet, 0, kScanmsk);
    } else if (D_003F7374) {
        x = x * 32 + 0x5800;
        const bool second = (FUN_00147e10() & 1) != 0;
        bool lower = !second;  // as linhas da segunda metade da textura
        int32_t back = lower ? 4 : 0;
        if (y & 0x10) {
            y += second ? 0x10 : -0x10;
            lower = second;
            back = second ? 0 : 4;
        }
        const int32_t first = lower ? half : 0, v = first * 16 - back + 4;
        sprite(packet, image, x, y, 32, width, first, rest, u0 * 16 + 4, v0 * 8 + v, u1 * 16 + 4, v1 * 8 + v);
    } else {
        sprite(packet, image, x * 16 + 0x6C00, y, 16, width, 0, image->height, u0 * 16 + 8, v0 * 16 + 8, u1 * 16 + 8, v1 * 16 + 8);
    }
}

// Um texto.
void text_draw(int32_t x, int32_t y, const uint16_t* text, int32_t length) {
    (port_hud_both && D_003F7374 && !D_003F7334 ? port_text_both : port_text)(x, y, text, length);
}

}
