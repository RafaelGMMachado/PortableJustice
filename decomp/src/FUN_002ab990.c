/* FUN_002ab990: avisa o alvo do dono e liga os bits 0x200200. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef int s64 __attribute__((mode(DI)));

typedef struct VEnt { s16 delta; s16 index; void *(*fn)(); } VEnt;
typedef struct Any { VEnt *vt; } Any;
typedef struct Owner { u8 p0[0xC]; Any *target; } Owner;
typedef struct Self { u8 p0[0x118]; Owner *owner; } Self;

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);

static inline Any *v0(Any *o, s32 n) {
    VEnt *e = &o->vt[n];
    return e->fn((char *)o + e->delta);
}

static inline void add(Any *o, Any *t, s32 v) {
    VEnt *e = &o->vt[5];
    ((void (*)(void *, Any *, s32))e->fn)((char *)o + e->delta, t, v);
}

static inline void mask(Any *o, s32 v) {
    VEnt *e = &o->vt[8];
    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, v);
}

void ScientificTank_v2(Self *self)
{
    Any *t = self->owner->target;

    if (t != 0) {
        add(v0(v0(t, 36), 7), t, 1);
        mask(v0(v0(t, 36), 13), 0xFFFE);
        FUN_00188fd0(t, actor_get_flags(t) | 0x200200);
    }
}
