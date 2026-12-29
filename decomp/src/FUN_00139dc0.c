#include "../include/function_names.h"
typedef signed short s16; typedef signed int s32; typedef float f32;
typedef int s64 __attribute__((mode(DI)));

struct VEnt { s16 delta; s16 index; void *(*fn)(); };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct Self {
    char pad0[4];
    void *h;
} Self;
typedef struct Tgt {
    struct VEnt *vt;
    char pad4[0x784 - 4];
    s32 f784;
} Tgt;

void *handle_target(void **h);

typedef Obj *(*GetFn)(void *);
typedef s64 (*FlagsFn)(void *);
typedef void (*SetFn)(void *, f32);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))

static inline void set70(Obj *b, f32 f)
{
    ((SetFn)b->vt[14].fn)(VTHIS(b, 14), f);
}

s32 EffectHoney_v2(Self *self)
{
    Tgt *t = handle_target(&self->h);
    Obj *a = ((GetFn)t->vt[41].fn)(VTHIS(t, 41));

    if ((((FlagsFn)a->vt[7].fn)(VTHIS(a, 7)) & ((s64)0x8000 << 20)) != 0 &&
        ((Tgt *)handle_target(&self->h))->f784 == 0) {
        set70(((GetFn)t->vt[42].fn)(VTHIS(t, 42)), 0.5f);
        return 1;
    }
    set70(((GetFn)t->vt[42].fn)(VTHIS(t, 42)), 1.0f);
    return 1;
}
