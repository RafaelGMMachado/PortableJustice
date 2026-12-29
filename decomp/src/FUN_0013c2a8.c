#include "../include/function_names.h"
typedef short s16; typedef int s32; typedef float f32;

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Target { char *vt; } Target;
typedef struct Obj {
    s32 f0;
    char handle[4];
    char *vt;
    char pad[0x6C];
    s32 count;
} Obj;

typedef Target *(*GetFn)(void *);
typedef void (*SetFn)(void *, f32);
typedef void (*DelFn)(void *, s32);

asm(".extern D_003FABF8, 4");
extern void *D_003FABF8;
extern Target *handle_target(void *);
extern s32 FUN_0010a648(void *);

#define VENT(vt, off) ((VEnt *)((vt) + (off)))

s32 EffectIceCube_v2(Obj *self)
{
    Target *t = handle_target(self->handle);
    Target *u;

    u = ((GetFn)VENT(t->vt, 0x150)->fn)((char *)t + VENT(t->vt, 0x150)->delta);
    ((SetFn)VENT(u->vt, 0x70)->fn)((char *)u + VENT(u->vt, 0x70)->delta, 0.0f);
    if (FUN_0010a648(D_003FABF8) != 4)
        self->count--;
    if (self->count < 0) {
        if (self)
            ((DelFn)VENT(self->vt, 0xA8)->fn)((char *)self + VENT(self->vt, 0xA8)->delta, 3);
    }
    return 1;
}
