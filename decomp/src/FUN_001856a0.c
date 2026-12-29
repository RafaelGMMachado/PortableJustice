/* Dois personagens com alturas que se cruzam: testa os circulos no chao. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct { f32 x, y; } V2;
typedef struct { f32 x, y, z; } V3;
typedef struct { V2 p; f32 r; } Circle;
struct VE { s16 d; s16 i; void *(*f)(void *); };
typedef struct { struct VE *vt; u8 pad[8]; f32 height; } Actor;

extern s32 FUN_00144a68(Circle *, Circle *, V2 *);

static inline V3 *pos(Actor *a)
{
    struct VE *e = &a->vt[1];
    return (V3 *)e->f((char *)a + e->d);
}

static inline f32 radius(Actor *a)
{
    struct VE *e = &a->vt[5];
    return ((f32 (*)(void *))e->f)((char *)a + e->d);
}

static inline void v2set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}

s32 FUN_001856a0(Actor *a, Actor *b, V2 *out)
{
    Circle ca;
    V2 pa __attribute__((aligned(16)));
    Circle cb __attribute__((aligned(16)));
    V2 pb __attribute__((aligned(16)));
    f32 r;
    s32 hit;

    if (pos(a)->z > pos(b)->z + b->height + 6.0f)
        hit = 0;
    else if (pos(a)->z + a->height < pos(b)->z - 6.0f)
        hit = 0;
    else {
        v2set(&pa, pos(a)->x, pos(a)->y);
        r = radius(a);
        ca.p = pa;
        ca.r = r;
        v2set(&pb, pos(b)->x, pos(b)->y);
        r = radius(b);
        cb.p = pb;
        cb.r = r;
        hit = FUN_00144a68(&ca, &cb, out);
    }
    return hit;
}
