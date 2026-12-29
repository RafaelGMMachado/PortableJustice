#include "../include/function_names.h"
typedef short s16; typedef int s32; typedef float f32;

typedef struct VEnt { s16 delta; s16 index; void (*fn)(void *, f32); } VEnt;
typedef struct Sub { char pad0[0x60]; s32 f60, f64, f68; } Sub;
typedef struct Obj {
    char *vt;
    char pad4[0x5C];
    char handle[0x34];
    s32 frame;
    char pad98[4];
    f32 last;
    f32 step;
    f32 base;
} Obj;

extern void *handle_target(void *);
extern void FUN_0030fd30(Obj *);

static inline void set_value(Obj *self, f32 v)
{
    VEnt *e = (VEnt *)(self->vt + 0x30);
    e->fn((char *)self + e->delta, v);
}

void FUN_00310298(Obj *self)
{
    set_value(self, self->base + self->step * (f32)self->frame);
    if (self->frame == 0x5A) {
        Sub *s = (Sub *)handle_target(self->handle);
        s->f60 = 1; s->f64 = 1; s->f68 = 1;
        set_value(self, self->last);
        FUN_0030fd30(self);
    }
}
