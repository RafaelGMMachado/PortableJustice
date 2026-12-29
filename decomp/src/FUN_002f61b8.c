#include "../include/function_names.h"
typedef short s16;
typedef float f32;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*fn)();
} VEnt;

typedef struct Self {
    VEnt *vt;
    char pad4[0x4EC - 4];
    V3 offset;
} Self;

extern void ScriptActor_v24(Self *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline V3 *v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
    return r;
}

/* Atualiza com a posicao deslocada e depois restaura a posicao original. */
void boss_QueenBee_v24(Self *self)
{
    V3 pos;
    V3 moved;

    pos = *(V3 *)self->vt[1].fn((char *)self + self->vt[1].d);
    self->vt[2].fn((char *)self + self->vt[2].d, v3_add(&moved, &pos, &self->offset));
    ScriptActor_v24(self);
    self->vt[2].fn((char *)self + self->vt[2].d, &pos);
}
