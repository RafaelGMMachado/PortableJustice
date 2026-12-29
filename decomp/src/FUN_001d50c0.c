#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { u8 pad00[4]; s32 length; } Anim;
typedef struct { u8 pad000[0x244]; Anim *anim; } Set;
typedef struct { u8 pad000[0xA8]; u8 player[0x1B8]; Set *set; } Actor;
typedef struct { Actor *actor; s32 f04; s32 end; } State;

extern s32 D_003F736C;

extern void FUN_00106a88(f32, void *, Anim *, s32);

void PlayerStateFlyStop_v1(State *self)
{
    Actor *a = self->actor;
    Anim *anim = a->set->anim;

    self->end = D_003F736C + anim->length;
    FUN_00106a88(0.1f, a->player, anim, 0x806);
}
