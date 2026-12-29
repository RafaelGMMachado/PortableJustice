/* FUN_001f1708 (EffectTimestop): estado ativo: aumenta o raio e termina quando o dono solta o botao, o tempo
   acaba ou o dono cai. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char anim[0x2C0];       /* 0x0A8 */
    s32 player;             /* 0x368 */
    char p36C[0x38C];
    char powers[0x8C];      /* 0x6F8 */
    s32 action;             /* 0x784 */
} Actor;

/* EffectTimestop (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x04 */
    char *vt;               /* 0x08 */
    s32 state;              /* 0x0C */
    V3 pos;                 /* 0x10 */
    f32 radius;             /* 0x1C */
    f32 maxRadius;          /* 0x20 */
    s32 height;             /* 0x24 */
    s32 power;              /* 0x28 */
    s32 timer;              /* 0x2C */
    s32 end;                /* 0x30 */
    s32 duration;           /* 0x34 */
    s32 sound;              /* 0x38 */
    f32 f3C;                /* 0x3C */
    char p40[0x18];
    Handle target[32];      /* 0x58 */
    Actor *o;               /* 0xD8 */
} Self;

typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

/* delete this: destrutor virtual com 3 */
static inline void self_delete(Self *self)
{
    if (self) {
        VE *e = (VE *)(self->vt + 0xA8);

        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

extern s64 actor_get_flags(void *);
extern void FUN_001f1708(Self *);
extern void FUN_001f1820(Self *);
extern void FUN_001f1c20(Self *);
extern void FUN_001f1df0(Self *);
extern void FUN_001f20a8(Self *);
extern void FUN_001f2598(Self *);
extern void FUN_001f28e0(Self *);
extern void *player_pad_input(s32);
extern s32 FUN_001c98d8(Actor *, void *);

void FUN_001f1708(Self *self)
{
    FUN_001f2598(self);
    FUN_001f1820(self);
    FUN_001f1c20(self);
    FUN_001f20a8(self);
    FUN_001f1df0(self);
    if (self->radius < self->maxRadius)
        self->radius += 5.0f;
    if (self->timer > self->end - 120)
        self->height = 200;
    if (self->radius >= self->maxRadius) {
        if (FUN_001c98d8(self->o, player_pad_input(self->o->player)) || self->timer > self->end - 120
            || (actor_get_flags(self->o) & 0x800000)) {
            FUN_001f28e0(self);
            self_delete(self);
        }
    }
}
