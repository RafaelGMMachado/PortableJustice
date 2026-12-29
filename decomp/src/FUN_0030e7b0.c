/* Vira o ator em direcao ao alvo guardado no handle dele. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void (*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Actor {
    VEnt *vt;
    char pad4[0xCC];
    void *target;       /* 0xD0 */
} Actor;

/* handle do jogo: mais de 8 bytes para receber o primeiro slot da pilha */
typedef struct Handle {
    void *p;
    s32 pad[3];
} Handle;

typedef struct Self {
    Actor *actor;
} Self;

extern void FUN_0030aab8(Actor *);
extern void *handle_target(void *);
extern void handle_set(void *, void *);
extern void list_free_all(void *);
extern s32 lib_fixunssfsi(f32);
extern void FUN_0030a938(Actor *, V3 *, f32);

static inline V3 *get_pos(void *o)
{
    VEnt *e = &((Obj *)o)->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->d);
}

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

void WMLeaderStateIdle_v3(Self *self)
{
    Handle h;

    FUN_0030aab8(self->actor);
    h.p = 0;
    handle_set(&h, handle_target(&self->actor->target));
    if (h.p != 0) {
        V3 *p = get_pos(handle_target(&h));
        V3 *q = get_pos(self->actor);
        V3 d;

        v3_set(&d, p->x - q->x, p->y - q->y, p->z - q->z);
        if (d.x != 0.0f || d.y != 0.0f || d.z != 0.0f) {
            V3 t;

            v3_norm(&t, &d);
            FUN_0030a938(self->actor, &d, 0.1f);
        }
    }
    list_free_all(&h);
}
