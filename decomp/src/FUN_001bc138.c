#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
extern s32 lib_fixunssfsi(f32);
typedef struct V2 { f32 x, y; } V2;
typedef struct Map {
    char p0[0x40];
    s32 x, y, w, h;
    char p50[2];
    s16 top;
    u16 data[1];
} Map;
typedef struct Item {
    s16 minX, minY, maxX, maxY;
    s32 mark;
    Map *map;
    u16 flags;
    s32 x, y, z;
    s16 c, s;
} Item;

extern struct { s32 v; } D_003F8578;
asm(".extern D_003F8578, 4");
extern f32 sqrtf(f32);
extern f32 FUN_001b5000(void *, V3 *);
extern void world_find_in_rect(void *, Item **, s32, f32, f32, f32, f32);

static inline f32 FMin(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}
static inline f32 FMax(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

f32 FUN_001bc138(void *g, BYREF_PARAM(V3, pos), BYREF_PARAM(V3, dir), s32 mode, f32 maxd)
{ BYREF_LOCAL(V3, pos) BYREF_LOCAL(V3, dir)
    V3 end;
    s32 p2;
    union { V3 v; V2 p; } u;
    s32 p3;
    Item *list[256];
    V2 r;
    V2 d;
    f32 len, inv, dist, best, lim;
    s32 n, mask, i;

#define p u.p
    dir.x *= 0.25f;
    dir.y *= 0.25f;
    len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (len < 0.01f) {
        if (dir.z < 0.0f)
            return pos.z - FUN_001b5000(g, &pos);
        return -1.0f;
    }
    maxd *= len;
    inv = 1.0f / len;
    dir.x *= inv;
    dir.y *= inv;
    dir.z *= inv;
    D_003F8578.v++;
    n = 0;
    dist = 0.0f;
    mask = mode << 16;
    while (dist * 0.25f < maxd) {
        if (n++ > 1000)
            return -1.0f;
        v3_scale(&u.v, &dir, 240.0f);
        v3_add(&end, &pos, &u.v);
        world_find_in_rect(g, list, 256, FMin(pos.x, end.x), FMin(pos.y, end.y), FMax(pos.x, end.x), FMax(pos.y, end.y));
        best = 1e11f;
        lim = dir.z < 0.0f ? -1e7f : pos.z;
        for (i = 0; list[i]; i++) {
            Item *it = list[i];
            Map *m = it->map;
            f32 z, c, s, t2;
            s32 x0, y0, x1, y1, ix, iy, w, h, k, cnt;
            u16 *data;

            if ((!mask || !(it->flags & 4)) && (f32)(m->top + it->z) < lim)
                continue;
            p.x = 0;
            p.y = 0;
            r.x = 0;
            r.y = 0;
            {
                f32 a0 = pos.x - (f32)it->x;
                f32 a1 = pos.y - (f32)it->y;

                z = pos.z - (f32)it->z;
                d.x = a0;
                d.y = a1;
            }
            c = it->c * (1.0f / 32767.0f);
            s = it->s * (1.0f / 32767.0f);
            if (it->flags & 1) {
                p.x = d.x * c + d.y * s;
                p.y = d.x * s - d.y * c;
                r.x = dir.x * c + dir.y * s;
                r.y = dir.x * s - dir.y * c;
            } else {
                p.x = d.x * c + d.y * s;
                p.y = -d.x * s + d.y * c;
                r.x = dir.x * c + dir.y * s;
                r.y = -dir.x * s + dir.y * c;
            }
            p.x *= 0.25f;
            p.y *= 0.25f;
            t2 = 0.0f;
            x0 = m->x;
            y0 = m->y;
            x1 = x0 + m->w;
            y1 = y0 + m->h;
            if (p.x < (f32)x0) {
                f32 f;

                if (r.x <= 0.01f)
                    continue;
                f = ((f32)x0 - p.x) / r.x;
                d.x = r.x * f;
                d.y = r.y * f;
                t2 += f;
                p.x += d.x;
                p.y += d.y;
                z += dir.z * f;
            }
            if ((f32)x1 < p.x) {
                f32 f;

                if (r.x >= -0.01f)
                    continue;
                f = ((f32)x1 - p.x) / r.x;
                d.x = r.x * f;
                d.y = r.y * f;
                t2 += f;
                p.x += d.x;
                p.y += d.y;
                z += dir.z * f;
            }
            if (p.y < (f32)y0) {
                f32 f;

                if (r.y <= 0.01f)
                    continue;
                f = ((f32)y0 - p.y) / r.y;
                d.x = r.x * f;
                d.y = r.y * f;
                t2 += f;
                p.x += d.x;
                p.y += d.y;
                z += dir.z * f;
            }
            if ((f32)y1 < p.y) {
                f32 f;

                if (r.y >= -0.01f)
                    continue;
                f = ((f32)y1 - p.y) / r.y;
                d.x = r.x * f;
                d.y = r.y * f;
                t2 += f;
                p.x += d.x;
                p.y += d.y;
                z += dir.z * f;
            }
            ix = (s32)p.x - m->x;
            iy = (s32)p.y - m->y;
            w = m->w;
            h = m->h;
            data = m->data;
            k = 0;
            cnt = 1;
            do {
                if (ix < 0 || iy < 0 || ix >= w || iy >= h) {
                    if (k++ >= 4)
                        break;
                } else {
                    s32 v = data[iy * w + ix] << 16;

                    if (z < (f32)((v >> 20) + (v & mask))) {
                        if (t2 < best)
                            best = t2;
                        break;
                    }
                }
                p.x += r.x;
                p.y += r.y;
                t2 += 1.0f;
                z += dir.z;
                ix = (s32)p.x - m->x;
                iy = (s32)p.y - m->y;
            } while (cnt++ <= 1000);
        }
        if (best < 1e10f) {
            f32 f = best + dist * 0.25f;

            if (f < maxd)
                return f * inv;
            return -1.0f;
        }
        dist += 240.0f;
        pos = end;
    }
    return -1.0f;
}
