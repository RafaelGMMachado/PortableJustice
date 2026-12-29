#include "../include/function_names.h"
asm(".extern D_003F8578, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;

struct HM {
    char p0[0x40];
    s32 ox;         /* 0x40 */
    s32 oy;         /* 0x44 */
    s32 w;          /* 0x48 */
    s32 h;          /* 0x4C */
    s16 minh;       /* 0x50 */
    s16 maxh;       /* 0x52 */
    u16 data[1];    /* 0x54 */
};

struct Cell {
    char p0[0xC];
    struct HM *hm;  /* 0x0C */
    u16 flags;      /* 0x10 */
    char p12[2];
    s32 x;          /* 0x14 */
    s32 y;          /* 0x18 */
    s32 base;       /* 0x1C */
    s16 c;          /* 0x20 */
    s16 s;          /* 0x22 */
};

extern s32 D_003F8578;
extern void world_find_in_rect(s32, struct Cell **, s32, f32, f32, f32, f32);
extern f32 lib_ceilf(f32);
extern f32 lib_floorf(f32);

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

static inline void v2set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}

f32 FUN_001b5610(s32 a0, V3 *pos, f32 r)
{
    V3 p;
    struct Cell *list[64];
    V3 *pp = &p;
    s32 best = -1000000;
    s32 k = 0;
    f32 m = fmax_s(12.0f, r);
    s32 n;
    f32 r2;

    p = *pos;
    D_003F8578++;
    world_find_in_rect(a0, list, 64, p.x - r, p.y - r, p.x + r, p.y + r);
    r *= 0.25f;
    r2 = r * r;
    n = lib_ceilf(r);

    for (k = 0; list[k]; k++) {
        struct Cell *c = list[k];
        struct HM *hm = c->hm;
        V2 d, loc;
        f32 cs, sn;
        s32 gx, gy, x, y, x0, x1, y0, y1, ox, oy, w;

        if (!(best < hm->maxh + c->base))
            continue;
        if ((f32)(hm->minh + c->base) > pp->z + m)
            continue;
        v2set(&d, pp->x - (f32)c->x, pp->y - (f32)c->y);
        cs = (f32)c->c * 3.0518509e-05f;
        sn = (f32)c->s * 3.0518509e-05f;
        loc.x = 0.0f;
        loc.y = 0.0f;
        if (c->flags & 1) {
            v2set(&loc, d.x * cs + d.y * sn, d.x * sn - d.y * cs);
        } else {
            v2set(&loc, d.x * cs + d.y * sn, -d.x * sn + d.y * cs);
        }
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
                s32 h;
                f32 fx, fy;
                if (ix < 0 || ix >= w)
                    continue;
                h = ((s16)hm->data[iy * w + ix] >> 4) + c->base;
                if (!(best < h))
                    continue;
                if (pp->z + m < (f32)h)
                    continue;
                fx = (f32)x - loc.x;
                fy = (f32)y - loc.y;
                if (!(fx * fx + fy * fy < r2))
                    continue;
                best = h;
                if (!(best < hm->maxh + c->base))
                    goto next;
            }
        }
    next:;
    }
    return (f32)best;
}
