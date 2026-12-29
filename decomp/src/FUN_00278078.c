/* Creature: aplica um efeito a todos os objetos dentro de um cubo em volta de um ponto.
 * Nomes sao hipoteses. */
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj Obj;
typedef struct VEnt {
    s16 delta;
    s16 index;
#ifdef __mips__
    void (*fn)(void *self, void *from, f32 radius, V3 *pos, void *arg);
#define HIT(e, to, self, radius, pos, arg) (e)->fn(to, self, radius, pos, arg)
#else  /* no console, a ordem entre inteiros e floats não importa */
    void (*fn)(void *self, void *from, V3 *pos, void *arg, f32 radius);
#define HIT(e, to, self, radius, pos, arg) (e)->fn(to, self, pos, arg, radius)
#endif
} VEnt;
struct Obj { VEnt *vt; };

extern void FUN_00182890(BYREF(V3) lo, BYREF(V3) hi, Obj **list, s32 max);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void FUN_00278078(void *self, BYREF_PARAM(V3, pos), void *arg, f32 radius)
{ BYREF_LOCAL(V3, pos)
    Obj *list[128];
    V3 lo;
    V3 hi;
    s32 i;

    v3_set(&lo, pos.x - radius, pos.y - radius, pos.z - radius);
    v3_set(&hi, pos.x + radius, pos.y + radius, pos.z + radius);
    FUN_00182890(BYREF_ARG(lo), BYREF_ARG(hi), list, 128);
    for (i = 0; list[i] != 0; i++) {
        Obj *o = list[i];
        VEnt *e = &o->vt[31];

        HIT(e, (char *)o + e->delta, self, radius, &pos, arg);
    }
}
