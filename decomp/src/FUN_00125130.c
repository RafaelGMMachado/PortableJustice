/* FUN_00125130: escolhe o ponto da explosão (meio do caminho até o alvo, se houver) e a solta conforme o tipo. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef V3 *(*PFV)(void *);

extern V3 FUN_001894d0(void *obj, u32 bone);
extern void FUN_00124920(V3 *pos, s32 type);
extern void FUN_00124be0(V3 *pos, f32 radius);

static inline V3 *vpos(Obj *o)
{
    VEnt *e = &o->vt[1];
    return ((PFV)e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

void FUN_00125130(void *self, u32 bone, s32 type, Obj *target)
{
    V3 p;
    V3 d;
    V3 half;
    V3 t;

    p = FUN_001894d0(self, bone);
    if (target != 0) {
        V3 *q = vpos(target);

        v3_set(&d, q->x - p.x, q->y - p.y, 0.0f);
        t = d;
        v3_mul(&half, &t, 0.5f);
        v3_add(&p, &p, &half);
    }
    switch (type) {
    case 0:
        FUN_00124be0(&p, 0.5f);
        break;
    case 1:
        FUN_00124920(&p, 1);
        break;
    case 2:
        FUN_00124be0(&p, 1.0f);
        break;
    case 3:
        FUN_00124920(&p, 3);
        break;
    }
}
