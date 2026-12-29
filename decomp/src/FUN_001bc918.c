/* FUN_001bc918: lança um raio pelo cenário e pelos objetos: devolve a fração do caminho até o primeiro choque
 * (-1 = nenhum), o objeto atingido e a normal. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;
typedef struct Ray2 { V2 o, d; } Ray2;
typedef struct Box2 { V2 c, half, ax, ay; } Box2;
struct VE { s16 d; s16 i; void *f; };
struct Ent { char *vt; s16 yaw; char p6[6]; f32 height; char p10[8]; V2 half; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFR)(V3 *, void *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))

extern char D_003D5CE0[];

extern f32 sqrtf(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 FUN_001457f8(Ray2 *, Box2 *, f32 *, V2 *, s32);
extern void FUN_00182890(V3 *, V3 *, struct Ent **, s32);
extern s64 actor_get_flags(void *);
extern f32 FUN_001bc138(void *, V3 *, V3 *, s32, f32);
extern f64 lib_fptodp(f32);
extern void debug_print(s32, const char *, ...);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}
static inline void v2set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}
static inline void v2ref(V2 *v, const f32 *x, const f32 *y)
{
    f32 a = *x;
    f32 b = *y;

    v->x = a;
    v->y = b;
}
static inline f32 fmin2(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a < b ? a : b;
#endif
}
static inline f32 fmax2(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a > b ? a : b;
#endif
}
static inline f32 dot3(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline f32 len3(V3 *a) { return sqrtf(dot3(a, a)); }
static inline f32 len2(V3 *a) { return sqrtf(a->x * a->x + a->y * a->y); }

static inline s32 bnot(s32 b) { return b ^ 1; }
static inline void v2copy(V2 *a, V2 *b) { *a = *b; }

f32 FUN_001bc918(void *map, BYREF_PARAM(V3, pos), BYREF_PARAM(V3, dir), f32 t, struct Ent *skip, struct Ent **out, s32 kind, s32 all, s32 world,
                 V3 *normal, s32 use3d)
{ BYREF_LOCAL(V3, pos) BYREF_LOCAL(V3, dir)
    V3 n, cur, nrm;
    struct Ent *list[256];
    V3 next, nn;
    union {
        struct { V3 lo; f32 p0; V3 hi; } b;
        struct { f32 p0[8]; V3 v; } v;
        struct { V2 p, x0, x1, x2; Ray2 seg; V2 a, x3, b, x4; Box2 box; f32 r, p1[3]; V2 c, x5, ax, x6; } r;
    } u;
    f32 d;
    V3 *pd = &dir;
    V3 *pp = &pos;
    struct Ent *hit;
    f32 wall, best, len, inv;
    s32 i;

    if (t <= 0.0f) {
        debug_print(2, D_003D5CE0, lib_fptodp(t));
        return -1.0f;
    }
    if (world)
        wall = FUN_001bc138(map, &pos, pd, kind, t);
    else
        wall = -1.0f;
    if (wall < 0.0f)
        best = t;
    else
        best = wall;
    if (out)
        *out = 0;
    if (use3d)
        len = len3(pd);
    else
        len = len2(pd);
    if (len < 0.01f)
        return -1.0f;
    v3set(&n, 0.0f, 0.0f, 0.0f);
    hit = 0;
    inv = 1.0f / len;
    i = (s32)(best * len / 240.0f) + 1;
    n.x = pd->x * inv;
    n.y = pd->y * inv;
    n.z = pd->z * inv;
    v3scale(pd, pd, inv * 240.0f);
    cur = *pp;
    v3set(&nrm, 0.0f, 0.0f, 0.0f);
    for (; i > 0; i--) {
        s32 k;

        v3set(&next, 0.0f, 0.0f, 0.0f);
        v3set(&nn, 0.0f, 0.0f, 0.0f);
        next.x = cur.x + pd->x;
        next.y = cur.y + pd->y;
        next.z = cur.z + pd->z;
        {
            v3set(&u.b.lo, fmin2(next.x, cur.x), fmin2(next.y, cur.y), -10000.0f);
            v3set(&u.b.hi, fmax2(next.x, cur.x), fmax2(next.y, cur.y), 10000.0f);
            FUN_00182890(&u.b.lo, &u.b.hi, list, 256);
        }
        for (k = 0; list[k]; k++) {
            struct Ent *o = list[k];

            if ((actor_get_flags(o) & 0x20200) && !(all && (actor_get_flags(o) & 0x40000)))
                continue;
            if (o == skip)
                continue;
            v2set(&u.r.p, 0.0f, 0.0f);
            d = -1.0f;
            if (actor_get_flags(o) & 0x2000) {
                s32 yaw;
                f32 c, s;

                v2set(&u.r.a, pp->x, pp->y);
                v2set(&u.r.b, len * n.x, len * n.y);
                u.r.seg.o = u.r.a;
                u.r.seg.d = u.r.b;
                v2ref(&u.r.c, &POS(o)->x, &POS(o)->y);
                {
                    f32 r = vflt(o, 0x28);

                    yaw = o->yaw;
                    v2copy(&u.r.box.c, &u.r.c);
                    u.r.box.half = o->half;
                    u.r.r = r;
                }
                c = FUN_00142c98(yaw);
                s = FUN_00142d50(yaw);
                v2set(&u.r.ax, -s, c);
                u.r.box.ax = u.r.ax;
                v2set(&u.r.ax, c, s);
                u.r.box.ay = u.r.ax;
                if (bnot(FUN_001457f8(&u.r.seg, &u.r.box, &d, &u.r.p, 0)))
                    continue;
                nn.x = u.r.p.x;
                nn.y = u.r.p.y;
                nn.z = 0.0f;
            } else {
                f32 r, dist;

                if (actor_get_flags(o) & 0x40000)
                    r = 60.0f;
                else
                    r = vflt(o, 0x28);
                {
                    V3 *a = POS(o);
                    V3 *b = POS(o);

                    dist = __builtin_fabsf(n.y * (a->x - pp->x) - n.x * (b->y - pp->y));
                }
                if (r < dist)
                    continue;
                {
                    V3 *a = POS(o);
                    V3 *b = POS(o);

                    d = n.x * (a->x - pp->x) + n.y * (b->y - pp->y);
                    d -= sqrtf(r * r - dist * dist);
                }
                if ((actor_get_flags(o) & 0x40000) && d < 0.0f)
                    d = 0.01f;
                if (d < 0.0f)
                    continue;
                d *= inv;
                v3set(&u.v.v, 1.0f, 0.0f, 0.0f);
                nn = u.v.v;
            }
            if (use3d) {
                f32 z = pp->z + n.z * d * len;

                if (z < POS(o)->z - 6.0f)
                    continue;
                if (POS(o)->z + o->height + 6.0f < z)
                    continue;
            }
            if (d < best) {
                best = d;
                hit = o;
                v3scale(&nn, &nn, 1.0f / sqrtf(dot3(&nn, &nn)));
                nrm = nn;
            }
        }
        cur = next;
    }
    if (out)
        *out = hit;
    if (normal)
        *normal = nrm;
    if (wall < 0.0f && !hit)
        return -1.0f;
    return best;
}
