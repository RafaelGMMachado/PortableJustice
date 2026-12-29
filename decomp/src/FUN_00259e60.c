/* FUN_00259e60: procura, numa caixa em volta do objeto, um alvo dentro do arco e da faixa de altura
 * pedidos; devolve 1 se achar. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;

extern void FUN_00182890(V3 *, V3 *, Obj **, s32);
extern s32 FUN_00259378(Obj *, V3 *, s16, s16, f32, f32);
extern u64 actor_get_flags(Obj *);

#define VCALL(o, n, type) \
    (((type (*)(void *))(o)->vt[n].fn)((char *)(o) + (o)->vt[n].delta))

static inline void v3set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3scale(V3 *r, V3 *a, f32 k) { v3set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3add(V3 *r, V3 *a, V3 *b) { v3set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline f32 add(f32 a, f32 b) { return a + b; }
static inline s32 valid(Obj *o)
{
    s32 r = 0;
    Obj *st = VCALL(o, 38, Obj *);

    if (VCALL(st, 4, s32) & 1) {
        r = 1;
        if (actor_get_flags(o) & ((u64)0x8000 << 21))
            r = 0;
    }
    return r;
}

s32 FUN_00259e60(Obj *self, f32 radius, f32 arc, f32 height, f32 span)
{
    V3 pos;
    V3 min;
    V3 max;
    V3 size;
    V3 ext;
    V3 size2;
    Obj *list[0x40];
    s32 i;
#define ext2 ext
    f32 z0, mid, hs;
    s16 half;
    f32 top;
    f32 lo;
    f32 z;

    pos = *VCALL(self, 1, V3 *);
    arc *= 65535.0f; arc /= 360.0f;
    z0 = pos.z; mid = z0 + height;
    span *= 0.5f; hs = span;
    lo = mid - hs; top = mid + hs;
    v3set(&size, radius, radius, radius);
    v3set(&size2, radius, radius, radius);
    v3scale(&ext, &size, 1.5f);
    v3sub(&min, &pos, &ext2);
    v3scale(&ext2, &size2, 1.5f);
    v3add(&max, &pos, &ext);
    lo = mid - hs; top = mid + hs;
    arc *= 0.5f; half = arc;
    FUN_00182890(&min, &max, list, 0x40);

    for (i = 0; list[i] != 0; i++) {
        Obj *o = list[i];
        f32 end;
        f32 z;

        z = VCALL(o, 1, V3 *)->z;
        end = z + VCALL(o, 7, f32);
        

        if (z < top && lo < end) {
            f32 dist = VCALL(self, 5, f32);
            s32 h = VCALL(self, 3, s32);

            if (FUN_00259378(o, &pos, h, half, dist, dist + radius)) {
                if (valid(o))
                    return 1;
            }
        }
    }
    return 0;
}
