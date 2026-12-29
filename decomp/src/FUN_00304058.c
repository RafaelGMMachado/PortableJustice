/* FUN_00304058: arma flags do personagem, chama metodos virtuais e marca bits de 64 bits. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef int s64 __attribute__((mode(DI)));

typedef struct VE { s16 delta; s16 pad; void *(*fn)(); } VE;
typedef struct Any { VE *vt; } Any;
typedef struct Hero {
    VE *vt;
    u8 p4[0x274];
    s32 f278;
    s32 f27C;
    s32 f280;
    u8 p284[0x234];
    Any sub;
} Hero;
struct Self { Hero *hero; u8 p4[8]; s32 fC; };

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);

static inline void sub_call(Any *o, s32 v) {
    VE *e = &o->vt[5];
    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, v);
}

static inline Any *q36(Hero *o) {
    VE *e = &o->vt[36];
    return e->fn((char *)o + e->delta);
}

static inline Any *q12(Any *o) {
    VE *e = &o->vt[12];
    return e->fn((char *)o + e->delta);
}

static inline void q2(Any *o) {
    VE *e = &o->vt[2];
    e->fn((char *)o + e->delta);
}

void TheKeyStateTeleport_v1(struct Self *self)
{
    self->hero->f278 = 1;
    self->hero->f27C = 1;
    self->hero->f280 = 0;
    sub_call(&self->hero->sub, 0);
    q2(q12(q36(self->hero)));
    FUN_00188fd0(self->hero, actor_get_flags(self->hero) | (((s64)0x8000 << 22) | 0x200));
    self->fC = 0;
}
