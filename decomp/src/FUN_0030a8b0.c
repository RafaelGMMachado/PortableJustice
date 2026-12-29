#include "../include/function_names.h"
typedef signed char s8; typedef signed short s16; typedef int s32;
typedef struct VGet { s16 delta; s16 index; void *(*fn)(void *); } VGet;
typedef struct VDo { s16 delta; s16 index; void (*fn)(void *); } VDo;
typedef struct Stat { char *vt; } Stat;
typedef struct Item { s32 f0; char *vt; } Item;
typedef struct Obj { char *vt; char pad004[0x58 - 4]; s8 cur; Item **items; } Obj;
extern void FUN_00256c10(Obj *, s32, s32, s32);

void boss_WMLeader_v24(Obj *self)
{
    VGet *g;
    VDo *d;
    Stat *s;
    Item *it;

    g = (VGet *)(self->vt + 0x150);
    s = (Stat *)g->fn((char *)self + g->delta);
    d = (VDo *)(s->vt + 0x38);
    d->fn((char *)s + d->delta);
    FUN_00256c10(self, 0, 1, 1);
    it = self->items[self->cur];
    d = (VDo *)(it->vt + 0x20);
    d->fn((char *)it + d->delta);
}
