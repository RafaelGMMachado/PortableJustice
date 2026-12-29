/* FUN_001e9ce0 (GLDome): registra um impacto na redoma: guarda a direção (normalizada) do centro do ator até
 * o ponto e a duração, numa fila circular de 20. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Handle {
    void *p;
} Handle;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE {
    s16 d;
    s16 pad;
    void *f;
} VE;

typedef struct Obj {
    VE *vt;
} Obj;

typedef struct Hit {
    s32 life;           /* 0x00 */
    V3 dir;             /* 0x04 */
} Hit;

typedef struct Dome {
    s32 f0;
    Handle actor;       /* 0x04 */
    char p8[0x40];
    s32 next;           /* 0x48 */
    Hit hits[20];       /* 0x4C */
} Dome;

extern void *handle_target(Handle *);
extern s32 lib_fixunssfsi(f32);

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline V3 *get_pos(Obj *o)
{
    VE *e = &o->vt[1];
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline f32 get_height(Obj *o)
{
    VE *e = &o->vt[7];
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

void FUN_001e9ce0(Dome *self, BYREF_PARAM(V3, pos), s32 life)
{ BYREF_LOCAL(V3, pos)
    Obj *o = (Obj *)handle_target(&self->actor);
    V3 *p = get_pos(o);
    V3 center;
    V3 t;
    V3 d;
    V3 *dst;

    v3_set(&t, 0, 0, get_height(o) * 0.5f);
    v3_add(&center, p, &t);
    self->hits[self->next].life = life;
    v3_sub(&d, &pos, &center);
    dst = &self->hits[self->next].dir;
    v3_norm(&t, &d);
    *dst = t;
    self->next++;
    if (self->next >= 20)
        self->next = 0;
}
