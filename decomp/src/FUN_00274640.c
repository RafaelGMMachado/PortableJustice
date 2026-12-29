/* Ponto a frente do objeto: posicao mais o raio na direcao do angulo. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj {
    VEnt *vt;       /* 0x00 */
    s16 angle;      /* 0x04 */
    char pad6[0x5E];
    f32 z;          /* 0x64 */
} Obj;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

static inline V3 *pos(Obj *o)
{
    VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 reach(Obj *o)
{
    VEnt *e = &o->vt[17];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

V3 FUN_00274640(Obj *self)
{
    V3 v;
    V3 *a = pos(self);
    V3 *b = pos(self);

    v3_set(&v, a->x, b->y, self->z);
    if (reach(self) != 0.0f) {
        v.x += FUN_00142c98(self->angle) * reach(self);
        v.y += FUN_00142d50(self->angle) * reach(self);
    }
    return v;
}
