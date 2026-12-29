/* FUN_001bd1c0: fração visível (0.25..) de uma posição: média ponderada de 3x3 bits de uma máscara em blocos de 16x16 */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct Blk { s32 w[8]; };

typedef struct Map {
    char p0[0x3C];
    s32 ox;         /* 0x3C */
    s32 oy;         /* 0x40 */
    s32 w;          /* 0x44 */
    s32 h;          /* 0x48 */
    struct Blk *bits; /* 0x4C */
} Map;

extern f32 lib_floorf(f32);

static inline s32 bit(struct Blk *bits, s32 w16, s32 x, s32 y)
{
    s32 i = (x & 0xF) + (y & 0xF) * 16;
    return (bits[(x >> 4) + (y >> 4) * w16].w[i >> 5] >> (i & 0x1F)) & 1;
}

/* No EE a struct por valor chega como ponteiro, e quem chama passa um ponteiro; no i386 ela iria na pilha. */
#ifdef __mips__
f32 visibility_at(Map *m, V3 pos)
{
#else
f32 visibility_at(Map *m, V3 *at)
{
    V3 pos = *at;
#endif
    struct Blk *bits = m->bits;
    s32 x, y, w16, tx, ty;
    f32 fx, fy, a, b, sum;

    if (bits == 0)
        return 1.0f;
    pos.x = pos.x * 0.083333336f;
    pos.y = pos.y * 0.083333336f;
    x = (s32)lib_floorf(pos.x);
    y = (s32)lib_floorf(pos.y);
    fx = pos.x - (f32)x;
    fy = pos.y - (f32)y;
    tx = x - 1;
    ty = y - 1;
    x = tx - m->ox;
    y = ty - m->oy;
    if (x < 0 || y < 0 || m->w - 4 < x || m->h - 4 < y)
        return 1.0f;
    w16 = m->w >> 4;
    a = 1.0f - fx;
    b = 1.0f - fy;
    sum = 0.0f;
    sum += (f32)bit(bits, w16, x, y) * a * b;
    sum += (f32)bit(bits, w16, x + 1, y) * b;
    sum += (f32)bit(bits, w16, x + 2, y) * fx * b;
    sum += (f32)bit(bits, w16, x, y + 1) * a;
    sum += (f32)bit(bits, w16, x + 1, y + 1);
    sum += (f32)bit(bits, w16, x + 2, y + 1) * fx;
    sum += (f32)bit(bits, w16, x, y + 2) * a * fy;
    sum += (f32)bit(bits, w16, x + 1, y + 2) * fy;
    sum += (f32)bit(bits, w16, x + 2, y + 2) * fx * fy;
    if (sum < 1.0f)
        sum = 1.0f;
    return sum * 0.25f;
}
