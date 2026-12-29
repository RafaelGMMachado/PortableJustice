#include "../include/function_names.h"
typedef signed short s16; typedef signed int s32; typedef float f32;

struct VEnt { s16 delta; s16 index; void *(*fn)(); };
typedef struct Obj { struct VEnt *vt; } Obj;

void *EffectHideAndSwitchToAction_type(void);
void *FUN_0017b380(s32);
#ifdef __mips__
void *EffectHideAndSwitchToAction_construct(void *, Obj *, f32, s32);
#else
void *EffectHideAndSwitchToAction_construct(void *, Obj *, s32, f32);
#endif

typedef Obj *(*GetFn)(void *);
typedef s32 (*FindFn)(void *, void *);
typedef s32 (*AddFn)(void *, void *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))
#define GET(o, i) (((GetFn)(o)->vt[i].fn)(VTHIS(o, i)))

static inline s32 list_add(Obj *l, void *p) { return ((AddFn)l->vt[2].fn)(VTHIS(l, 2), p); }

s32 FUN_0013f2a8(Obj *self, s32 a1, f32 t)
{
    Obj *l = GET(self, 42);
    struct VEnt *e = &l->vt[4];
    char *o = (char *)l + e->delta;
    void *p;

    if (((FindFn)e->fn)(o, EffectHideAndSwitchToAction_type()) == 0) {
#ifdef __mips__
        p = EffectHideAndSwitchToAction_construct(FUN_0017b380(0x10), self, t, a1);
#else
        p = EffectHideAndSwitchToAction_construct(FUN_0017b380(0x10), self, a1, t);
#endif
        return list_add(GET(self, 42), p);
    }
    return 0;
}
