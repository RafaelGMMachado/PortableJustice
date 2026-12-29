#include "../include/function_names.h"
typedef signed short s16; typedef signed int s32; typedef unsigned int u32; typedef float f32;

struct VEnt { s16 delta; s16 index; void *(*fn)(); };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct Self {
    s32 until;
    s32 f4;
    void *key;
    u32 voice;
} Self;

extern s32 D_003F736C;
s32 FUN_00108860(void *, void *, u32, s32);
void FUN_0030d188(Obj *, s32, f32, f32, f32, f32, f32);

typedef Obj *(*GetFn)(void *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))
#define GET(o, i) (((GetFn)(o)->vt[i].fn)(VTHIS(o, i)))

static inline Obj *part(Obj *o) { Obj *a = GET(o, 36); return GET(a, 8); }
static inline Obj *pos(Obj *o) { Obj *p = part(o); return GET(p, 11); }

s32 WMLeaderStateAttack_TailWhipAttack_v4(Self *self, Obj *actor)
{
    if (self->voice != 0) {
        if (FUN_00108860(pos(actor), self->key, self->voice, 1) == 0) {
            FUN_0030d188(actor, 0x40000000, 100.0f, 150.0f, 60.0f, 15.0f, 500.0f);
            self->voice = 0;
        }
    }
    return D_003F736C < self->until - 15;
}
