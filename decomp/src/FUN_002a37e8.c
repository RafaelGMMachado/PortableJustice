#include "../include/function_names.h"
typedef signed short s16; typedef int s32;
typedef struct VGet { s16 delta; s16 index; void *(*fn)(void *); } VGet;
typedef struct VSet { s16 delta; s16 index; void (*fn)(void *, s32); } VSet;
typedef struct Stat { char *vt; } Stat;
typedef struct Obj { char *vt; } Obj;
extern void FUN_002586b8(Obj *, s32, s32);

static inline Stat *get_stat(Obj *o)
{
    VGet *e = (VGet *)(o->vt + 0x138);
    return (Stat *)e->fn((char *)o + e->delta);
}

void JLH_Collectible_v24(Obj *self)
{
    Stat *s;
    VSet *e;

    FUN_002586b8(self, 1, 1);
    s = get_stat(self);
    e = (VSet *)(s->vt + 0x58);
    e->fn((char *)s + e->delta, 0x64ACC8);
    s = get_stat(self);
    e = (VSet *)(s->vt + 0x68);
    e->fn((char *)s + e->delta, 0x201E4878);
}
