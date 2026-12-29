/* FUN_0025cfe0: comando de script: distância no plano até o alvo, menos o raio do ator; 10000 sem alvo. Nomes são hipóteses. */
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    s16 d;
    s16 i;
    void *f;
} VEnt;
/* Objeto polimórfico: ator do handle ou um componente dele. */
typedef struct Obj {
    VEnt *vt;       /* 0x00 */
    u8 pad04[0x28];
    char *name;     /* 0x2C */
} Obj;
typedef struct Handle {
    Obj *p;
} __attribute__((aligned(16))) Handle;

typedef Obj *(*GetFn)(void *);
typedef struct V3 {
    f32 x, y, z;
} V3;
typedef f32 (*FltFn)(void *);
typedef V3 *(*PosFn)(void *);
typedef s32 (*IntFn)(void *);

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern f32 sqrtf(f32 x);

/* Construtor do handle: zera e resolve o id. */
static inline void handle_open(Handle *h, s32 id)
{
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((GetFn)e->f)((char *)o + e->d);
}

/* Componente de alvo do ator. */
static inline Obj *target_of(Handle *h)
{
    return vget(vget(vget(FUN_00393d48(h), 36), 9), 6);
}

static inline s32 vgeti(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((IntFn)e->f)((char *)o + e->d);
}

static inline f32 vgetf(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((FltFn)e->f)((char *)o + e->d);
}

static inline V3 *vpos(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PosFn)e->f)((char *)o + e->d);
}

s32 FUN_0025cfe0(void *ctx, s32 *args)
{
    Handle h;

    handle_open(&h, args[1]);
    if (h.p != 0 && vgeti(target_of(&h), 4) != 0) {
        V3 p = *vpos(FUN_00393d48(&h), 1);
        V3 *q = vpos(target_of(&h), 8);
        f32 dx = p.x - q->x;
        f32 dy = p.y - q->y;
        f32 d = sqrtf(dx * dx + dy * dy);

        d -= vgetf(FUN_00393d48(&h), 5);

        if (d < 0.0f) {
            d = 0.0f;
        }
        return (s32)d;
    }
    return 10000;
}
