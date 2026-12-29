/* EffectAquamanBlock: avança o nível do bloqueio ou termina e se apaga. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Hero {
    VEnt *vt;
    char pad4[0x780];
    s32 mode;       /* 0x784 */
} Hero;
typedef struct Self {
    s32 f0;
    s32 handle;     /* 0x4 */
    VEnt *vt;       /* 0x8 */
    u16 active:1;   /* 0xC */
    u16 level:3;
} Self;

extern void *handle_target(s32 *);

static inline Obj *part(Hero *o)
{
    VEnt *e = &o->vt[39];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void set_mask(Obj *o, s32 v)
{
    VEnt *e = &o->vt[9];

    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, v);
}

static inline void destroy(Self *o)
{
    if (o) {
        VEnt *e = &o->vt[21];

        ((void (*)(void *, s32))e->fn)((char *)o + e->delta, 3);
    }
}

static inline s32 is_blocking(Hero *h)
{
    return h->mode == 0xF;
}

s32 EffectAquamanBlock_v2(Self *self)
{
    Hero *h = handle_target(&self->handle);

    if (!self->active || !is_blocking(h)) {
        set_mask(part(h), 0);
        destroy(self);
        return 0;
    }
    if (self->level < 5u) {
        Obj *p = part(h);
        VEnt *e = &p->vt[9];
        char *t = (char *)p + e->delta;

        ((void (*)(void *, s32))e->fn)(t, 1 << (++self->level + 5));
    }
    return 1;
}
