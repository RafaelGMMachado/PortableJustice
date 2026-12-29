#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 d; s16 i; V3 *(*f)(void *); } VEnt;
typedef struct { VEnt *vt; } Obj;

typedef struct {
    VEnt *vt;
    char pad004[0x1CC];
    s64 flags;
    char pad1D8[0x68];
    s32 active;
} Self;

typedef struct { char pad[0x6C]; Obj *obj; char pad70[0x48]; } Player;
extern Player D_006C2D60[];
extern f32 sqrtf(f32);

static inline V3 *get_pos(void *o)
{
    VEnt *e = &((Obj *)o)->vt[1];
    return e->f((char *)o + e->d);
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3norm(V3 *v)
{
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v3set(v, v->x * inv, v->y * inv, v->z * inv);
}

s32 Creature_v32(Self *self, s16 *out, s32 player)
{
    Obj *o;
    V3 d;
    V3 *p;
    V3 *q;

    if (!self->active)
        goto none;
    o = D_006C2D60[player].obj;
    if (!o)
        return 0;
    if (self->flags & 0x6000) {
    none:
        return 0;
    }
    p = get_pos(o);
    q = get_pos(self);
    v3sub(&d, p, q);
    v3norm(&d);
    *out = 0;
    return 0;
}
