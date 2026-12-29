/* PlayerBotStateAttack: tira o próximo ataque da fila de bits e devolve o tipo dele. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Self {
    Obj *hero;
    char pad4[0x20];
    union {
        struct { u16 queue:4; u16 count:3; } b;   /* 0x24 */
        struct { u64 lo:4; u64 count:3; } __attribute__((packed, aligned(4))) w;
        s32 raw;
    } u;
} Self;

extern s32 FUN_001ca4f0(Obj *);

static inline Obj *get_part(Obj *o)
{
    VEnt *e = &o->vt[37];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 part_ready(Obj *o)
{
    VEnt *e = &o->vt[7];

    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

s32 FUN_001e4780(Self *self)
{
    s32 r;

    if (self->u.b.count == 0)
        return 0;
    r = 1;
    if (self->u.b.queue & 1)
        r = 2;
    if (part_ready(get_part(self->hero))) {
        if (FUN_001ca4f0(self->hero) == 1)
            r = 7;
        else if (FUN_001ca4f0(self->hero) == 4)
            r = 6;
    }
    self->u.b.queue >>= 1;
    {
        u16 c = ((u64)self->u.w.count & 7);

        self->u.w.count = c - (u64)1;
    }
    return r;
}
