/* FUN_00179450: revela no minimapa (nibble alto do byte 1 de cada célula) um círculo de raio 8 em volta da posição */
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;

extern f32 sqrtf(f32);
extern void FUN_00179800(V2 *, f32 *, f32 *);
extern s32 D_003FAE10;
extern s32 D_003FAE14;
extern u8 D_005B6BD0[];

static inline s32 iround(f32 f)
{
    if (f >= 0.0f)
        return (s32)(f + 0.5f);
    return (s32)(f - 0.5f);
}

void FUN_00179450(BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    V2 a;
    f32 cx, cy;
    s32 xlo, xhi, ylo, yhi, x, y, lim;

    a.x = pos.x;
    a.y = pos.y;
    FUN_00179800(&a, &cx, &cy);
    xlo = iround(cx - 8.0f);
    if (xlo < 0)
        xlo = 0;
    xhi = iround(cx + 8.0f);
    if (D_003FAE10 - 1 < xhi)
        xhi = D_003FAE10 - 1;
    ylo = iround(cy - 8.0f);
    if (ylo < 0)
        ylo = 0;
    yhi = iround(cy + 8.0f);
    if (D_003FAE14 - 1 < yhi)
        yhi = D_003FAE14 - 1;
    for (y = ylo; y <= yhi; y++) {
        for (x = xlo; x <= xhi; x++) {
            f32 dx = cx - (f32)x;
            f32 dy = cy - (f32)y;
            f32 d2 = dx * dx + dy * dy;
            if (d2 <= 64.0f) {
                f32 d = sqrtf(d2);
                f32 t = (1.0f - d * 0.125f) * 254.0f;
                s32 v = iround(t);
                u8 *q;
                s32 cur;
                u8 *base;
                s32 off;
                if (v >= 0x100)
                    v = 0xFF;
                v >>= 4;
                base = D_005B6BD0;
                q = &base[x * 2 + y * 0x1B0];
                cur = q[1] >> 4;
                if (cur < v)
                    cur = v;
                q[1] = (q[1] & 0xF) | (cur << 4);
            }
        }
    }
}
