/* Devolve a cor (r, g, b, a) do tipo 0 a 5 do objeto; fora disso r = g = b = 0xFF e `a` fica como estava.
 * Nomes são hipóteses. */
#include "../include/common.h"

typedef struct Self {
    char pad0[0xAC];
    s32 kind;   /* 0xAC */
} Self;

static inline void set4(s32 *r, s32 *g, s32 *b, s32 *a, s32 x, s32 y, s32 z, s32 w)
{
    *r = x;
    *g = y;
    *b = z;
    *a = w;
}

void FUN_0026b4b0(Self *self, s32 *r, s32 *g, s32 *b, s32 *a)
{
    *r = *g = *b = 0xFF;
    if (self->kind == 0) {
        set4(r, g, b, a, 0xEC, 0x1D, 0x0, 0x2C);
    } else if (self->kind == 1) {
        set4(r, g, b, a, 0xA3, 0x3A, 0xE, 0x35);
    } else if (self->kind == 2) {
        set4(r, g, b, a, 0x80, 0x0, 0xDA, 0x2C);
    } else if (self->kind == 3) {
        set4(r, g, b, a, 0x0, 0xDC, 0x1E, 0x2C);
    } else if (self->kind == 4) {
        set4(r, g, b, a, 0x0, 0x53, 0xF3, 0x36);
    } else if (self->kind == 5) {
        set4(r, g, b, a, 0xB2, 0x80, 0x0, 0x1C);
    }
}
