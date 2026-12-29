#include "../include/function_names.h"
typedef signed short s16; typedef signed int s32; typedef float f32;

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *(*fn)(); };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct Tgt {
    struct VEnt *vt;
    char pad4[0x28];
    char *name;
} Tgt;
typedef struct Self {
    char pad0[0x494];
    Tgt *f494;
} Self;

extern char D_003E7328[];
s32 lib_strcasecmp(char *, char *);
f32 sqrtf(f32);

typedef Obj *(*GetFn)(void *);
typedef V3 (*PosFn)(void *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))

s32 boss_Brainiac_v25(Self *self, Tgt *o)
{
    Obj *a;
    V3 v;

    if (o == self->f494) {
        return 1;
    }
    if (lib_strcasecmp(o->name, D_003E7328) != 0) {
        return 0;
    }
    a = ((GetFn)o->vt[35].fn)(VTHIS(o, 35));
    v = ((PosFn)a->vt[5].fn)(VTHIS(a, 5));
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) < 10.0f;
}
