/* FUN_002acab8: se ainda nao ativo, monta um golpe do proprio objeto (valor da parte + 10) e o entrega a FUN_0026cd58. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct H H;
typedef struct V3 { f32 x, y, z; } V3;

struct Hit {
    H *a;
    H *b;
    f32 amt;
    f32 amt2;
    u32 flags;
    V3 pos;
    s32 x20;
    s32 x24;
};

typedef struct VE { s16 delta; s16 pad; void *(*fn)(); } VE;
typedef struct Any { VE *vt; } Any;
typedef struct Obj { VE *vt; u8 p4[0x114]; s32 active; } Obj;

void handle_set(H **a0, char *a1);
void Breakable_v30(Obj *a0, struct Hit *a1);
void FUN_00380f70(void *a0, s32 a1);

static inline void hzero(H **h) { *h = 0; }
static inline void hset(H **h, char *x) { handle_set(h, x); }

static inline void vzero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void hit_init(struct Hit *h, void *a, void *b)
{
    hzero(&h->a);
    hset(&h->a, (char *)a);
    hzero(&h->b);
    hset(&h->b, (char *)b);
    h->amt = 0.0f;
    h->flags = 0;
    vzero(&h->pos);
    h->x20 = 0;
    h->x24 = 1;
}

static inline Any *part(Obj *o) {
    VE *e = &o->vt[41];
    return e->fn((char *)o + e->delta);
}

static inline f32 value(Any *o) {
    VE *e = &o->vt[9];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

void FUN_002acab8(Obj *self)
{
    struct Hit hit;

    if (self->active == 0) {
        hit_init(&hit, self, 0);
        hit.amt = value(part(self)) + 10.0f;
        Breakable_v30(self, &hit);
        FUN_00380f70(&hit, 2);
    }
}
