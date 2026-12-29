#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    /* 0x00 */ char pad0[0x40];
    /* 0x40 */ u64 bits;
} Actor;

typedef struct {
    /* 0x00 */ s32 f0;
    /* 0x04 */ s32 f4;
    /* 0x08 */ void *vt;
    /* 0x0C */ s32 fC;
    /* 0x10 */ s32 f10;
} Self;

extern char D_003B3198[];
extern void Effect_construct(void *, void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);

Self *EffectFlashFadeActor_construct(Self *self, Actor *actor, s32 v) {
    Effect_construct(self, actor);
    self->f10 = v;
    self->fC = 0;
    self->vt = D_003B3198;
    FUN_00188fd0(actor, actor_get_flags(actor) | 0x200);
    self->fC = 0;
    if ((u32)((u8)(actor->bits >> 50) & 0x3F) < 0x3F) {
        self->f10 = 1;
    }
    return self;
}
