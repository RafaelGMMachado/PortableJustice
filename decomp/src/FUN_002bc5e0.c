#include "../include/function_names.h"
typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32;

typedef struct VEnt { s16 delta; s16 index; s32 (*fn)(void *); } VEnt;
typedef struct VEntP { s16 delta; s16 index; void *(*fn)(void *); } VEntP;
typedef struct Info { char pad0[0x10]; u8 type; } Info;
typedef struct Data { char base[0xC]; u16 c, e; u8 kind; } Data;
typedef struct Src { char *vt; } Src;
typedef struct Obj {
    char *vt;
    Src *src;
    char pad8[0x14];
    Data data;
} Obj;

extern void FUN_0019d0c0(Data *, Data *);

static inline void data_assign(Data *d, Data *s)
{
    FUN_0019d0c0(d, s);
    d->c = s->c;
    d->e = s->e;
    d->kind = s->kind;
}

void StandardAction_v9(Obj *self, Data *src)
{
    VEntP *g = (VEntP *)(self->vt + 0x50);

    if (((Info *)g->fn((char *)self + g->delta))->type != 0x12) {
        Data *d = &self->data;
        Src *s;
        VEnt *e;

        data_assign(d, src);
        s = self->src;
        e = (VEnt *)(s->vt + 0x30);
        d->c = e->fn((char *)s + e->delta);
    }
}
