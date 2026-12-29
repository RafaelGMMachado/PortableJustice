#include "../include/function_names.h"
typedef signed short s16; typedef int s32; typedef float f32;
typedef struct VGet { s16 delta; s16 index; void *(*fn)(void *); } VGet;
typedef struct VF { s16 delta; s16 index; f32 (*fn)(void *); } VF;
typedef struct Self { char *vt; } Self;
typedef struct Stat { char *vt; } Stat;
typedef struct Msg { s32 f0; s32 f4; f32 f8; s32 fC; s32 flags; } Msg;
extern void Breakable_v30(Self *, Msg *);

static inline Stat *get_stat(Self *o)
{
    VGet *e = (VGet *)(o->vt + 0x148);
    return (Stat *)e->fn((char *)o + e->delta);
}

void QueenBeeFloor_v30(Self *self, Msg *msg)
{
    Stat *s;
    VF *e;

    if (msg->flags & 0x02000000) {
        s = get_stat(self);
        e = (VF *)(s->vt + 0x58);
        msg->f8 = e->fn((char *)s + e->delta) + 10.0f;
        Breakable_v30(self, msg);
    }
}
