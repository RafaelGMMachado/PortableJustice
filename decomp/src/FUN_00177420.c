/* Expande a máscara de 4 bits (108x108) para o canal alto da imagem de 216x216, interpolando. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7C10, 4");

typedef struct Pix { u8 lo; u8 b : 4; u8 a : 4; } Pix;

extern char D_003D06C0[];
extern Pix D_005B6BD0[216][216];
extern s32 D_003F7C10;
extern void debug_print(s32, const char *, ...);

s32 FUN_00177420(u8 *src)
{
    s32 x, y, x2, y2, x3, y3;

    debug_print(2, D_003D06C0);
    for (y = 0; y < 216; y += 2) {
        for (x = 0; x < 216; x += 4) {
            D_005B6BD0[y][x].a = *src >> 4;
            D_005B6BD0[y][x + 2].a = *src & 0xF;
            src++;
        }
    }
    for (y2 = 0; y2 < 216; y2 += 2) {
        for (x2 = 1; x2 < 215; x2 += 2)
            D_005B6BD0[y2][x2].a = (D_005B6BD0[y2][x2 - 1].a + D_005B6BD0[y2][x2 + 1].a + 1) >> 1;
        D_005B6BD0[y2][215].a = D_005B6BD0[y2][214].a;
    }
    for (x3 = 0; x3 < 216; x3++) {
        for (y3 = 1; y3 < 215; y3 += 2)
            D_005B6BD0[y3][x3].a = (D_005B6BD0[y3 - 1][x3].a + D_005B6BD0[y3 + 1][x3].a + 1) >> 1;
        D_005B6BD0[215][x3].a = D_005B6BD0[214][x3].a;
    }
    return D_003F7C10;
}
