/* FUN_0025c150: comando de script: estado do ator (1, 2 ou o valor de um componente). Nomes são hipóteses. */
#include "../include/function_names.h"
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
} Handle;

typedef Obj *(*GetFn)(void *);
typedef struct V3 {
    f32 x, y, z;
} V3;
typedef f32 (*FltFn)(void *);
typedef V3 *(*PosFn)(void *);
typedef s32 (*IntFn)(void *);

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern s64 actor_get_flags(void *o);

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

s32 FUN_0025c150(void *ctx, s32 *args)
{
    Handle h;
    s32 r = 1;

    handle_open(&h, args[1]);
    if (h.p != 0) {
        if (actor_get_flags(FUN_00393d48(&h)) & 0x100000) {
            V3 *pos = vpos(FUN_00393d48(&h), 1);

            if (vgetf(vget(FUN_00393d48(&h), 39), 16) + 24.0f < pos->z) {
                r = 2;
            }
        } else {
            r = vgeti(vget(vget(FUN_00393d48(&h), 36), 7), 8);
        }
    }
    return r;
}
