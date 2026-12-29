/* Procura, nas grades de altura em volta de pos, uma celula com a marca `mask` a menos de r. Devolve 1.0
 * se achar, 0.0 se nao. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F8578, 4");
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 x, y; } V2;
struct HM { u8 p0[0x40]; s32 ox, oy, w, h; s16 minh, maxh; s16 data[1]; };
struct Cell { u8 p0[0xC]; struct HM *hm; u16 flags; u8 p12[2]; s32 x, y, base; s16 c, s; };

extern s32 D_003F8578;
extern void world_find_in_rect(s32, struct Cell **, s32, f32, f32, f32, f32);
extern f32 lib_ceilf(f32);
extern f32 lib_floorf(f32);

static inline void v2set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}

f32 FUN_001b6210(s32 grid, BYREF_PARAM(V3, pos), s32 mask, f32 r)
{ BYREF_LOCAL(V3, pos)
    V3 *pp = &pos;
    struct Cell *list[64];
    V2 d;
    V2 loc __attribute__((aligned(16)));
    f32 r2;
    s32 n, k;
    s32 none = -1000000;

    D_003F8578++;
    world_find_in_rect(grid, list, 64, pp->x - r, pp->y - r, pp->x + r, pp->y + r);
    r *= 0.25f;
    r2 = r * r;
    n = lib_ceilf(r);
    for (k = 0; list[k]; k++) {
        struct Cell *c = list[k];
        struct HM *hm = c->hm;
        f32 cs, sn;
        s32 x, y, x0, x1, y0, y1, gx, gy, ox, oy, w;

        if (hm->maxh + c->base <= none)
            continue;
        v2set(&d, pp->x - (f32)c->x, pp->y - (f32)c->y);
        cs = (f32)c->c * 3.0518509e-05f;
        sn = (f32)c->s * 3.0518509e-05f;
        loc.x = 0.0f;
        loc.y = 0.0f;
        if (c->flags & 1)
            v2set(&loc, d.x * cs + d.y * sn, d.x * sn - d.y * cs);
        else
            v2set(&loc, d.x * cs + d.y * sn, -d.x * sn + d.y * cs);
        loc.x *= 0.25f;
        loc.y *= 0.25f;
        gx = lib_floorf(loc.x);
        gy = lib_floorf(loc.y);
        x0 = gx - n;
        x1 = gx + n + 1;
        y0 = gy - n;
        y1 = gy + n + 1;
        ox = hm->ox;
        oy = hm->oy;
        w = hm->w;
        for (y = y0; y <= y1; y++) {
            s32 iy = y - oy;
            if (iy < 0 || iy >= hm->h)
                continue;
            for (x = x0; x <= x1; x++) {
                s32 ix = x - ox;
                f32 fx, fy;
                if (ix < 0 || ix >= w)
                    continue;
                if (!(hm->data[iy * w + ix] & mask))
                    continue;
                fx = (f32)x - loc.x;
                fy = (f32)y - loc.y;
                if (fx * fx + fy * fy < r2)
                    return 1.0f;
            }
        }
    }
    return 0.0f;
}
