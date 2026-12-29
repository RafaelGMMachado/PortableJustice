/* Passo de um ator no ar: trava a altura abaixo de uma fracao do maximo e troca de estado.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct {
    struct VEnt *vt;
    u8 pad4[0x48C - 4];
    u8 queue[0x4B0 - 0x48C];
    s32 state;
    u8 pad4B4[0x4D8 - 0x4B4];
    s32 flying;
    s32 low;
    s32 done;
    u8 pad4E4[0x5C8 - 0x4E4];
    s32 active;
} Self;
typedef struct {
    u8 pad0[8];
    f32 height;
    u8 padC[4];
    u32 flags;
    V3 vel;
} Move;

extern V3 D_004D5838;

extern s32 FUN_002c5390(Self *);
extern void FUN_002c8a10(Self *);
extern void FUN_002c7660(Self *, void *);
extern void ScriptActor_v30(Self *, Move *);
extern void FUN_002c9250(Self *);

typedef Obj *(*ObjFn)(void *);
typedef f32 (*FltFn)(void *);

#define VCALL(T, o, i) (((T)(o)->vt[i].fn)((char *)(o) + (o)->vt[i].delta))

static inline f32 stat(Obj *o, s32 i)
{
    return VCALL(FltFn, o, i);
}

static inline f32 top(Self *self)
{
    return stat(VCALL(ObjFn, self, 41), 11);
}

static inline f32 range(Self *self)
{
    return stat(VCALL(ObjFn, self, 41), 9);
}

/* A comparacao por funcao impede o fold de juntar 7 e 8 num teste de faixa. */
static inline s32 is(s32 a, s32 b)
{
    return a == b;
}

static inline s32 can_drop(s32 s)
{
    return !is(s, 7) && !is(s, 8) && !is(s, 3) && !is(s, 2);
}

static inline s32 can_land(s32 s)
{
    return !is(s, 7) && !is(s, 8) && !is(s, 3) && !is(s, 2) && !is(s, 9);
}

void boss_BigBrainiac_v30(Self *self, Move *move)
{
    f32 z;
    s32 snap;
    f32 ratio;

    if (self->active == 0)
        return;
    move->flags &= 0x83FFFFFF;
    z = 0.0f;
    snap = 0;
    move->vel = D_004D5838;
    {
        f32 d = top(self) - move->height;

        ratio = d / range(self);
    }
    if (self->flying == 0) {
        snap = 1;
    } else {
        if (self->low == 0 && self->done == 0 && ratio < 0.65f) {
            f32 lim;

            snap = 1;
            lim = range(self) * 0.65f;
            z = top(self) - lim;
            if (can_drop(self->state)) {
                self->active = 1;
                if (FUN_002c5390(self) <= 0)
                    FUN_002c8a10(self);
            }
        }
        if (self->flying != 0 && self->low != 0 && self->done == 0 && ratio < 0.35f) {
            f32 lim;

            snap = 1;
            lim = range(self) * 0.35f;
            z = top(self) - lim;
            if (can_land(self->state) && FUN_002c5390(self) <= 0)
                FUN_002c7660(self, self->queue);
        }
    }
    if (snap)
        move->height = z;
    ScriptActor_v30(self, move);
    if (top(self) <= 0.0f)
        FUN_002c9250(self);
}
