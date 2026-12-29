#include "../include/common.h"

/* Hipotese: mira um disparo no alvo, antecipando o deslocamento pela velocidade dele. */
typedef struct { f32 x, y, z; } V3;

typedef struct Obj Obj;
typedef struct { s16 delta; s16 pad; void *(*fn)(void *); } VPos;
typedef struct { s16 delta; s16 pad; f32 (*fn)(void *); } VFlt;
struct Obj {
    char *vt;
};

extern f32 sqrtf(f32); /* FUN_0036e610 */
extern void FUN_001423f8(V3 *, void *, V3 *);
extern void FUN_00270b18(Obj *, V3 *, V3 *);

static inline V3 *pos(Obj *o) { VPos *e = (VPos *)(o->vt + 8); return (V3 *)e->fn((char *)o + e->delta); }
static inline f32 speed(Obj *o) { VFlt *e = (VFlt *)(o->vt + 0x28); return e->fn((char *)o + e->delta); }
static inline f32 height(Obj *o) { VFlt *e = (VFlt *)(o->vt + 0x38); return e->fn((char *)o + e->delta); }
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_norm(V3 *v)
{
    f32 l = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= l;
    v->y *= l;
    v->z *= l;
}
static inline f32 fmin_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

void FUN_00270248(Obj *self, Obj *target, f32 dist)
{
    V3 dir, out, aim, lead, diff, step;
    f32 k;

    v3_set(&dir, pos(self)->x - pos(target)->x,
           pos(self)->y - pos(target)->y,
           pos(self)->z - pos(target)->z);
    v3_set(&out, 0.0f, 0.0f, 0.0f);
    v3_set(&aim, 0.0f, 0.0f, 0.0f);
    v3_norm(&dir);
    v3_sub(&diff, pos(target), pos(self));
    v3_scale(&step, &dir, speed(target));
    v3_add(&lead, &diff, &step);
    aim = lead;
    aim.z = height(target) * 0.75f;
    FUN_001423f8(&out, (char *)self + 0x118, &aim);
    lead = dir;
    lead.z = 0.0f;
    k = fmin_(dist, 40.0f);
    v3_scale(&lead, &lead, k);
    FUN_00270b18(self, &out, &lead);
}
