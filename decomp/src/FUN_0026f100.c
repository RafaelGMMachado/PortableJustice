/* Hipotese: FUN_0026f100(self, other, out) calcula um ponto recuado de self, para longe de other. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Self {
    VEnt *vt;
    s32 pad4;
    f32 dist;           /* 0x8 */
} Self;

extern void DummyActor_type(void);
extern void GameObject_type(void);
extern void *lib_dynamic_cast(void *from, void (*to)(void), s32 pub, void *address, void (*sub)(void), void *subptr);
extern f32 sqrtf(f32);

static inline V3 *get_pos(void *o)
{
    VEnt *e = &((Obj *)o)->vt[1];
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline V3 v3_sub(const V3 *a, const V3 *b)
{
    V3 r;
    v3_set(&r, a->x - b->x, a->y - b->y, a->z - b->z);
    return r;
}

static inline void v3_norm(V3 *v)
{
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v3_set(v, v->x * inv, v->y * inv, v->z * inv);
}

void FUN_0026f100(Self *self, Obj *other, V3 *out)
{
    V3 n;
    V3 *p;
    V3 *q;

    if (!other)
        return;
    if (lib_dynamic_cast(other->vt[0].f, DummyActor_type, 1, (char *)other + other->vt[0].d, GameObject_type, other))
        return;
    v3_set(&n, 0.0f, 0.0f, 0.0f);
    p = get_pos(self);
    q = get_pos(other);
    n = v3_sub(p, q);
    v3_norm(&n);
    out->x = get_pos(self)->x - n.x * self->dist;
    out->y = get_pos(self)->y - n.y * self->dist;
    out->z = get_pos(self)->z + 40.0f;
}
