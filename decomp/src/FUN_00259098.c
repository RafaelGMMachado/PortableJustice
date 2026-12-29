/* FUN_00259098: conta os objetos do filtro de `self` mais perto de `other` que o próprio `self`
 * (caixa de 450 em volta de `other`). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Slot { s16 delta; s16 index; void *fn; } Slot;
typedef struct Obj { Slot *vt; } Obj;

typedef struct Filter { s64 v; } Filter;
extern Filter D_003F7D88;
asm(".extern D_003F7D88, 16");

extern void FUN_00182890(V3 *lo, V3 *hi, Obj **out, s32 max);
extern s64 actor_get_flags(Obj *o);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline V3 *get_pos(Obj *o) { Slot *e = &o->vt[1]; return ((V3 *(*)(void *))e->fn)((char *)o + e->delta); }
static inline f32 dist2(const V3 *a, const V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    return x * x + y * y + z * z;
}

#define TEAM_MASK ((s64)0xF000 << 21)

s32 FUN_00259098(Obj *self, Obj *other)
{
    Obj *found[128];
    V3 lo, hi, p, q;
    s32 n = 0;
    s32 i;
    s64 old;
    f32 best;
    f32 r = 450.0f;

    v3_set(&lo, get_pos(other)->x - r, get_pos(other)->y - r, get_pos(other)->z - r);
    v3_set(&hi, get_pos(other)->x + r, get_pos(other)->y + r, get_pos(other)->z + r);
    old = D_003F7D88.v;
    D_003F7D88.v = (~actor_get_flags(self) & TEAM_MASK) | 0x40800000;
    FUN_00182890(&lo, &hi, found, 128);
    D_003F7D88.v = old;
    p = *get_pos(self);
    q = *get_pos(other);
    best = dist2(&p, &q);
    for (i = 0; found[i] && i < 128; i++) {
        if (actor_get_flags(found[i]) & actor_get_flags(self) & TEAM_MASK) {
            if (found[i] != self) {
                V3 t = *get_pos(found[i]);

                if (dist2(&t, &q) < best)
                    n++;
            }
        }
    }
    return n;
}
