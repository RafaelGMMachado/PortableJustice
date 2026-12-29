/* FUN_00187f28: testa se dois objetos se tocam: círculos, alturas e, se algum tem caixa, o teste com caixa. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y; } V2;
typedef struct { f32 x, y, z; } V3;
typedef struct { V2 c; f32 r; } Circle;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Obj {
    VEnt *vt;
    s32 pad4;
    s32 pad8;
    f32 h;          /* 0x0C */
} Obj;
typedef V3 *(*PFV)(void *);
typedef f32 (*PFF)(void *);

extern V2 D_003FAA50;
extern s64 actor_get_flags(Obj *);
extern s32 FUN_00144a68(Circle *a, Circle *b, V2 *out);
extern s32 FUN_00185870(Obj *a, Obj *b, V2 *out);
extern s32 FUN_00185af8(Obj *a, Obj *b, V2 *out);

static inline V3 *pos(Obj *o)
{
    VEnt *e = &o->vt[1];
    return ((PFV)e->f)((char *)o + e->d);
}

static inline f32 radius(Obj *o)
{
    VEnt *e = &o->vt[5];
    return ((PFF)e->f)((char *)o + e->d);
}

static inline void v2set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
static inline void circle_set(Circle *c, V2 *p, f32 r) { c->c = *p; c->r = r; }

s32 FUN_00187f28(Obj *a, Obj *b)
{
    Circle ca;
    V2 ta;
    Circle cb;
    V2 tb;
    V3 *px;
    V3 *py;
    V3 *qx;
    V3 *qy;
    s32 hit;

    if ((actor_get_flags(a) | actor_get_flags(b)) & 0x200)
        return 0;
    hit = 0;
    px = pos(a);
    py = pos(a);
    v2set(&ta, px->x, py->y);
    circle_set(&ca, &ta, radius(a));
    qx = pos(b);
    qy = pos(b);
    v2set(&tb, qx->x, qy->y);
    circle_set(&cb, &tb, radius(b));
    if (FUN_00144a68(&ca, &cb, 0)) {
        V3 *pa = pos(a);

        if (!(pos(b)->z + b->h + 6.0f < pa->z) && !(pos(a)->z + a->h < pos(b)->z - 6.0f))
            hit = 1;
    }
    if ((actor_get_flags(a) | actor_get_flags(b)) & 0x2000) {
        if (actor_get_flags(a) & actor_get_flags(b) & 0x2000)
            hit = FUN_00185870(a, b, &D_003FAA50);
        else if (actor_get_flags(a) & 0x2000)
            hit = FUN_00185af8(b, a, &D_003FAA50);
        else
            hit = FUN_00185af8(a, b, &D_003FAA50);
    }
    return hit;
}
