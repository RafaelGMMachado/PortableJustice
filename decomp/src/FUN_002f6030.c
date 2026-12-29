#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s16 d; s16 pad; void *(*f)(void *); } VEnt;
typedef struct Level Level;
typedef struct Actor {
    VEnt *vt;
    char pad4[0x49C - 4];
    f32 ceiling;
    char pad4a0[8];
    s32 locked;
    char pad4ac[0x4B8 - 0x4AC];
    s32 window;
    s32 boost;
    char pad4c0[4];
    s32 slow;
    char pad4c8[0x510 - 0x4C8];
    s32 flag510;
} Actor;
typedef struct Input {
    char pad0[8];
    f32 y;
    char padc[4];
    u32 buttons;
} Input;

void ScriptActor_v30(Actor *, Input *);

static inline void *body_of(Actor *a)
{
    VEnt *e = (VEnt *)((char *)a->vt + 0x148);
    return e->f((char *)a + e->d);
}

static inline f32 height_of(void *b)
{
    VEnt *e = (VEnt *)(*(char **)b + 0x58);
    return ((f32 (*)(void *))e->f)((char *)b + e->d);
}

void boss_QueenBee_v30(Actor *self, Input *in)
{
    f32 y = in->y;
    u32 b = in->buttons;

    if (self->slow != 0) {
        y *= 0.25f;
        in->y = y;
    }
    if (self->boost > 0 || self->locked != 0) {
        in->buttons = b & 0xF3FFFFFF;
    } else {
        s32 t = 0x5A;

        if (b & 0x08000000) {
            self->boost = t;
        }
        if (b & 0x04000000) {
            if (self->window > 0) {
                self->boost = t;
            } else {
                self->window = 0x3C;
            }
        }
    }
    if (in->buttons & 0x02000000) {
        self->flag510 = 1;
    }
    if (self->locked == 0) {
        f32 limit = self->ceiling - 0.1f;

        if (height_of(body_of(self)) - y < limit) {
            in->y = height_of(body_of(self)) - limit;
        }
        ScriptActor_v30(self, in);
    }
}
