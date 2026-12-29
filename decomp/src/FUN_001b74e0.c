/* FUN_001b74e0: esfera de raio r andando de pos ate pos + dir contra as grades de altura das celulas
 * (irma da FUN_001b5610). Devolve a fracao do caminho ate o primeiro toque (1.0 sem toque) e, em outN,
 * a normal horizontal no ponto de toque. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8578, 4");
#include "../include/common.h"
#include "../include/ee_abi.h"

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

extern struct { s32 v; } D_003F8578;
extern void world_find_in_rect(s32, struct Cell **, s32, f32, f32, f32, f32);
extern f32 lib_ceilf(f32);
extern f32 lib_floorf(f32);
extern f32 sqrtf(f32);

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}
static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}
static inline s32 *imin(s32 *a, s32 *b) { return *a > *b ? b : a; }
static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }

static inline f32 ssqrt(f32 x)
{
    if (0.0f < x)
        return sqrtf(x);
    return 0.0f;
}
static inline void v2set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}
static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3add(V3 *r, V3 *a, V3 *b) { v3set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3scale(V3 *r, V3 *a, f32 k) { v3set(r, a->x * k, a->y * k, a->z * k); }

f32 FUN_001b74e0(s32 a0, BYREF_PARAM(V3, pos), BYREF_PARAM(V3, dir), f32 r, s32 mask, V3 *outN, f32 *height)
{ BYREF_LOCAL(V3, pos) BYREF_LOCAL(V3, dir)
    V3 *pp = &pos;
    V3 *dp = &dir;
    struct Cell *list[256];
    V3 dirn;
    struct { f32 best; s32 pad; V2 p; } hit;
    union { V2 loc; V3 hp; } u;
    V2 ldir, d2;
    V3 tmp, dd;
    s32 gx, ex, gy, ey;
    f32 m, h0, bx0, bx1, by0, by1;
    f32 len, inv, r2;
    s32 n, zmin, k;

    h0 = height ? *height : r;
    m = fmax_s(12.0f, h0);
    D_003F8578.v++;
    bx0 = fmin_s(pp->x, pp->x + dp->x) - r;
    by0 = fmin_s(pp->y, pp->y + dp->y) - r;
    bx1 = fmax_s(pp->x, pp->x + dp->x) + r;
    by1 = fmax_s(pp->y, pp->y + dp->y) + r;
    world_find_in_rect(a0, list, 256, bx0, by0, bx1, by1);
    dp->x *= 0.25f;
    r *= 0.25f;
    dp->y *= 0.25f;
    r2 = r * r;
    len = sqrtf(dp->x * dp->x + dp->y * dp->y);
    inv = 1.0f / len;
    v3set(&dirn, dp->x * inv, dp->y * inv, dp->z * inv);
    n = lib_ceilf(r);
    zmin = lib_floorf(fmin_s(pp->z, pp->z + dp->z));
    hit.best = len;

    for (k = 0; list[k]; k++) {
        struct Cell *c = list[k];
        struct HM *hm = c->hm;
        f32 cs, sn;
        s32 x, y, x0, x1, y0, y1, ox, oy, w;

        if (!(c->flags & 4) && (f32)(hm->maxh + c->base) < (f32)zmin + m)
            continue;
        cs = (f32)c->c * 3.0518509e-05f;
        sn = (f32)c->s * 3.0518509e-05f;
        u.loc.x = 0.0f;
        u.loc.y = 0.0f;
        ldir.x = 0.0f;
        ldir.y = 0.0f;
        v2set(&d2, pp->x - (f32)c->x, pp->y - (f32)c->y);
        if (c->flags & 1) {
            v2set(&u.loc, d2.x * cs + d2.y * sn, d2.x * sn - d2.y * cs);
            v2set(&ldir, dirn.x * cs + dirn.y * sn, dirn.x * sn - dirn.y * cs);
        } else {
            v2set(&u.loc, d2.x * cs + d2.y * sn, -d2.x * sn + d2.y * cs);
            v2set(&ldir, dirn.x * cs + dirn.y * sn, -dirn.x * sn + dirn.y * cs);
        }
        u.loc.x *= 0.25f;
        u.loc.y *= 0.25f;
        gx = lib_floorf(u.loc.x);
        gy = lib_floorf(u.loc.y);
        ex = lib_floorf(u.loc.x + ldir.x * len);
        ey = lib_floorf(u.loc.y + ldir.y * len);
        x0 = *imin(&gx, &ex) - n;
        y0 = *imin(&gy, &ey) - n;
        x1 = *imax(&gx, &ex) + n + 1;
        y1 = *imax(&gy, &ey) + n + 1;
        ox = *&hm->ox;
        oy = *&hm->oy;
        w = *&hm->w;
        for (y = y0; y <= y1; y++) {
            s32 iy = y - oy;
            if (iy < 0 || iy >= hm->h)
                continue;
            for (x = x0; x <= x1; x++) {
                s32 ix = x - ox;
                s32 h, v, x4, y4;
                f32 fx, fy, cr, t, d;
                if (ix < 0 || ix >= hm->w)
                    continue;
                v = (s16)hm->data[iy * w + ix];
                if (v & mask)
                    h = 0x7D00;
                else
                    h = (v >> 4) + c->base;
                if ((f32)h < (f32)zmin + m)
                    continue;
                fx = (f32)x - u.loc.x;
                fy = (f32)y - u.loc.y;
                cr = fx * ldir.y - fy * ldir.x;
                if (r + 0.01f < __builtin_fabsf(cr))
                    continue;
                t = fx * ldir.x + fy * ldir.y;
                if (t < 0.0f)
                    continue;
                if ((f32)h < pp->z + t * dirn.z + m)
                    continue;
                d = t - ssqrt(r2 - cr * cr);
                if (!(d < hit.best))
                    continue;
                if (!(1e-05f < d))
                    continue;
                hit.best = d;
                x4 = x * 4;
                y4 = y * 4;
                if (c->flags & 1) {
                    hit.p.x = (f32)x4 * cs + (f32)y4 * sn + (f32)c->x;
                    hit.p.y = (f32)x4 * sn - (f32)y4 * cs + (f32)c->y;
                } else {
                    hit.p.x = (f32)x4 * cs - (f32)y4 * sn + (f32)c->x;
                    hit.p.y = (f32)x4 * sn + (f32)y4 * cs + (f32)c->y;
                }
            }
        }
    }
    if (len <= hit.best)
        return 1.0f;
    if (outN) {
        f32 dx, dy, il;

        v3set(&u.hp, 0.0f, 0.0f, 0.0f);
        v3scale(&dd, &dirn, hit.best);
        v3add(&tmp, pp, &dd);
        u.hp = tmp;
        dx = u.hp.x - hit.p.x;
        dy = u.hp.y - hit.p.y;
        il = 1.0f / sqrtf(dx * dx + dy * dy);
        v3set(outN, dx * il, dy * il, 0.0f);
    }
    return hit.best * inv;
}
