#include "../include/function_names.h"
#include "../include/common.h"

/* Atualiza a corrida de um ator: gira na direcao do movimento e avanca o ciclo de animacao do passo. */

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Clip {
    s32 f0;
    s32 len;             /* 0x04 */
} Clip;

typedef struct Track {
    Clip *clip;          /* 0x00 */
    s32 f4;
    f32 weight;          /* 0x08 */
    f32 rate;            /* 0x0C */
    s32 f10, f14;
    f32 time;            /* 0x18 */
    s32 f1C;
} Track;

typedef struct Actor {
    char pad00[4];
    s16 angle;           /* 0x04 */
    char pad06[0xA6];
    s8 count;            /* 0xAC */
    char padAD[3];
    Track track[1];      /* 0xB0 */
    char padD0[0x298];
    void *body;          /* 0x368 */
} Actor;

typedef struct Vel {
    char pad00[0x18];
    f32 x;               /* 0x18 */
    f32 y;               /* 0x1C */
} Vel;

typedef struct Self {
    s32 f0;
    s32 handle;          /* 0x04 */
    VEnt *vt;            /* 0x08 */
    s32 index;           /* 0x0C */
    f32 turn;            /* 0x10 */
    s32 flags;           /* 0x14 */
} Self;

extern int abs(int);
extern Actor *handle_target(s32 *);
extern Vel *player_pad_input(void *);
extern f32 FUN_001c5390(void *);
extern f32 sqrtf(f32);
extern short FUN_00142d70(f32, f32);
extern s32 FUN_00181660(void *);
extern short FUN_001440e0(s32, s32, f32, f32, f32);
extern void FUN_001c8be8(Actor *, f32);

static inline f32 fmin(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    asm("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

static inline void *vptr(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];

    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vfloat(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

s32 EffectFootShuffle_v2(Self *self)
{
    Actor *actor = handle_target(&self->handle);
    Vel *vel;
    f32 speed;
    f32 v;

    if (!(self->flags & 1)) {
        if (self != 0) {
            VEnt *e = &self->vt[21];

            ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
        }
        return 0;
    }
    vel = player_pad_input(actor->body);
    speed = FUN_001c5390(actor->body);
    v = speed * sqrtf(vel->x * vel->x + vel->y * vel->y);
    if (speed < v) {
        v = speed;
    }
    if (v > 0.01f) {
        s32 dir = FUN_00142d70(vel->x, vel->y);
        s32 off = FUN_00181660(actor->body) + 0x41C2;
        s16 ang = dir - off;
        s32 diff = abs(ang - actor->angle);
        f32 t;

        t = (f32)diff / 7000.0f;
        if (1.0f < t) {
            t = 1.0f;
        }
        if (actor->count >= self->index + 1) {
            if (t > 0.01f) {
                for (; actor->track[self->index].time >= (f32)actor->track[self->index].clip->len; actor->track[self->index].time -= (f32)actor->track[self->index].clip->len)
                    ;
                actor->track[self->index].time += t;
                if (actor->track[self->index].weight <= 0.0f) {
                    actor->track[self->index].weight = 0.0f;
                    actor->track[self->index].rate = 1.0f / 12.0f;
                } else if (actor->track[self->index].rate < 0.0f) {
                    actor->track[self->index].rate = 1.0f / 12.0f;
                }
            } else {
                actor->track[self->index].weight = fmin(actor->track[self->index].weight, 1.0f);
                actor->track[self->index].rate = -1.0f / 12.0f;
            }
        }
        if (self->index + 1 >= actor->count || (self->flags & 4)) {
            s32 old = actor->angle;
            Obj *o = (Obj *)handle_target(&self->handle);

            o = vptr(o, 42);
            actor->angle = FUN_001440e0(old, ang, self->turn * vfloat(o, 13), -1.0f, -1.0f);
        }
    } else {
        if (actor->count >= self->index + 1) {
            actor->track[self->index].weight = fmin(actor->track[self->index].weight, 1.0f);
            actor->track[self->index].rate = -1.0f / 12.0f;
        }
    }
    FUN_001c8be8(actor, 1.0f);
    return 1;
}
