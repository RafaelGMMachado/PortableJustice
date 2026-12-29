/* Vira o objeto aos poucos para o ponto p. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

extern s16 FUN_00142d70(f32, f32);
extern s16 FUN_001440e0(s32, s16, f32, f32, f32);

static inline V2 *get_pos(Obj *o)
{
    VEnt *e = &o->vt[1];

    return ((V2 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 get_dir(Obj *o)
{
    VEnt *e = &o->vt[3];

    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

void FUN_002cb748(Obj *self, V2 *p)
{
    f32 dy = p->y - get_pos(self)->y;
    s16 a = FUN_00142d70(dy, p->x - get_pos(self)->x);
    VEnt *e = &self->vt[4];
    char *t = (char *)self + e->delta;

    ((void (*)(void *, s16))e->fn)(t, FUN_001440e0(get_dir(self), a, 0.1f, -1.0f, -1.0f));
}
