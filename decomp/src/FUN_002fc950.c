/* Segue o alvo guardado pelo dono: passa a direcao (normalizada) ate ele e conta um temporizador.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct H { void *p; } H;
/* Handle local: o alinhamento de 16 deixa o struct na pilha desde a declaracao (slot sp+0). */
typedef struct HLocal { H h; } __attribute__((aligned(16))) HLocal;

typedef struct VEnt {
    s16 d;
    s16 pad;
    V3 *(*fn)(void *);
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Self {
    char *owner;        /* 0x00 */
    char pad4[0x44];
    s32 timer;          /* 0x48 */
} Self;

extern void *handle_target(H *);
extern void handle_set(H *, void *);
extern void list_free_all(H *);
extern void FUN_002fabc8(void *, V3 *, f32);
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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline V3 *get_pos(void *o)
{
    VEnt *e = &((Obj *)o)->vt[1];

    return e->fn((char *)o + e->d);
}

void TheKeyStateIdle_v3(Self *self)
{
    HLocal h;

    h.h.p = 0;
    handle_set(&h.h, handle_target((H *)(self->owner + 0x504)));
    if (h.h.p) {
        V3 *a = get_pos(handle_target(&h.h));
        V3 *b = get_pos(self->owner);
        V3 d;

        v3_set(&d, a->x - b->x, a->y - b->y, a->z - b->z);
        if (!(d.x == 0.0f && d.y == 0.0f && d.z == 0.0f)) {
            V3 n;

            v3_norm(&n, &d);
            FUN_002fabc8(self->owner, &d, 0.1f);
        }
    }
    if (self->timer > 0)
        self->timer--;
    list_free_all(&h.h);
}
