#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef int s64 __attribute__((mode(DI)));

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Slot { s16 delta; s16 index; void *fn; } Slot;
typedef struct Obj { Slot *vt; } Obj;

typedef struct Filter { s64 v; } Filter;
extern Filter D_003F7D88;
asm(".extern D_003F7D88, 16");

extern void FUN_00182890(V3 *lo, V3 *hi, Obj **out, s32 max);
extern s64 actor_get_flags(Obj *o);
extern s32 FUN_00255798(Obj *o, Obj *self);
extern short FUN_00142d70(f32 y, f32 x);

#define SLOT(o, off) ((Slot *)((u8 *)(o)->vt + (off)))
#define VFN(o, off, type) ((type)SLOT(o, off)->fn)
#define VTHIS(o, off) ((void *)((u8 *)(o) + SLOT(o, off)->delta))

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline V3 *get_pos(Obj *o) { return VFN(o, 8, V3 *(*)(void *))(VTHIS(o, 8)); }
static inline f32 get_f(Obj *o, s32 off) { return VFN(o, off, f32 (*)(void *))(VTHIS(o, off)); }
static inline s32 get_i(Obj *o, s32 off) { return VFN(o, off, s32 (*)(void *))(VTHIS(o, off)); }
static inline Obj *get_o(Obj *o, s32 off) { return VFN(o, off, Obj *(*)(void *))(VTHIS(o, off)); }

Obj *FUN_00253f68(Obj *self, s16 flags, s64 mask, s64 filter)
{
    Obj *found[192];
    V3 p = *get_pos(self);
    Obj *range = get_o(get_o(self, 0x120), 0x68);
    Obj *best = 0;
    f32 bestDist;
    f32 r;
    s64 old;
    Obj **it;

    old = D_003F7D88.v;
    D_003F7D88.v = filter;
    {
        V3 lo;
        V3 hi;

        v3_set(&lo, p.x - get_f(range, 0x28), p.y - get_f(range, 0x28), p.z - get_f(range, 0x28));
        v3_set(&hi, p.x + get_f(range, 0x28), p.y + get_f(range, 0x28), p.z + get_f(range, 0x28));
        FUN_00182890(&lo, &hi, found, 192);
    }
    D_003F7D88.v = old;
    r = get_f(range, 0x28);
    bestDist = r * r;
    if (found[0]) {
    it = found;
    do {
        if (*it != self && (actor_get_flags(*it) & mask) == mask) {
            if (!(flags & 4) || FUN_00255798(*it, self)) {
                V3 q = *get_pos(*it);
                f32 dx = p.x - q.x;
                f32 dy = p.y - q.y;
                f32 d = dx * dx + dy * dy;
                f32 rr = get_f(*it, 0x28);

                d -= rr * rr;
                if (!(bestDist < d)) {
                    f32 m = get_f(range, 0x18);

                    if (m * m < d) {
                        V3 dir;
                        s32 diff;

                        v3_sub(&dir, &q, &p);
                        { s16 a = FUN_00142d70(dir.y, dir.x) - get_i(self, 0x18); diff = __builtin_abs(a); }
                        if (get_i(range, 0x38) < diff)
                            continue;
                    }
                    best = *it;
                    bestDist = d;
                }
            }
        }
    } while (*++it);
    }
    return best;
}
