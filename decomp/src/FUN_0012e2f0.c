#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *f; } VEnt;
typedef struct { VEnt *vt; } Obj;

typedef struct {
    s32 f00;
    char h[4];
    VEnt *vt;
    s32 end;
    f32 rate;
    f32 scale;
    s16 count;
    s16 pad1A;
    s16 period;
} Self;

extern Obj *handle_target(void *);
extern s64 actor_get_flags(void *);
extern s32 D_003F736C;
asm(".extern D_003F736C, 4");

static inline void *vcall(void *o, s32 slot)
{
    VEnt *e = &((Obj *)o)->vt[slot];
    return ((void *(*)(void *))e->f)((char *)o + e->d);
}

static inline f32 vcallf(void *o, s32 slot)
{
    VEnt *e = &((Obj *)o)->vt[slot];
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

s32 EffectRegenerate_v2(Self *self)
{
    if ((actor_get_flags(handle_target(self->h)) & 0x800000) || (self->end && D_003F736C >= self->end)) {
        if (self) {
            VEnt *e = (VEnt *)((char *)self->vt + 0xA8);
            ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
        }
        return 0;
    }
    if (self->count++ >= self->period) {
        Obj *o;
        VEnt *e;
        char *t;

        self->count = 0;
        o = vcall(handle_target(self->h), 41);
        e = &o->vt[10];
        t = (char *)o + e->d;
        ((void (*)(void *, f32))e->f)(t, vcallf(vcall(handle_target(self->h), 41), 11) + self->rate * self->scale);
    }
    return 1;
}
