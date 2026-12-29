/* Restaura o estado gravado em p e devolve quantos bytes foram consumidos. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *(*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef void (*SetF)(void *, f32);

typedef struct Self {
    VEnt *vt;
    char pad4[0xE8 - 4];
    s32 state;
} Self;

extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);

s32 boss_TheKeyPortal_v27(Self *self, char *p)
{
    char *start = p;
    VEnt *e;
    Obj *o;
    VEnt *f;

    p += 4;
    self->state = *(s32 *)(p - 4);
    e = &self->vt[41];
    o = (Obj *)e->fn((char *)self + e->delta);
    f = &o->vt[10];
    p += 4;
    ((SetF)f->fn)((char *)o + f->delta, *(f32 *)(p - 4));
    if (self->state == 4) {
        FUN_00188fd0(self, actor_get_flags(self) & ~0x200);
    }
    return p - start;
}
