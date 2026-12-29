#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef struct Self { void *vt; u8 sub[0x11C]; u8 tail[4]; } Self;
extern u8 D_003C3138[];
void IBehavior_construct_003941d8(Self *);
void StandardAnimation_construct(void *);
void AnimationOnlyAction_construct(void *, void *);

Self *AnimationOnlyBehavior_construct(Self *self) {
    IBehavior_construct_003941d8(self);
    self->vt = D_003C3138;
    StandardAnimation_construct(self->sub);
    AnimationOnlyAction_construct(self->tail, self->sub);
    return self;
}
