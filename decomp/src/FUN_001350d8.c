#include "../include/function_names.h"
#include "../include/common.h"
struct O { s32 f0; s32 f4; void *vt; u8 flags; char pad[3]; void *f10; };
extern char D_003B33C0[];
void Effect_construct(struct O *, void *);
s64 actor_get_flags(void *);
void *FUN_0017c778(s32);
void *Power_GlowOscillator_construct(void *, void *, s32, s32, s32, s32, s32, f32);
void FUN_00135208(struct O *);

struct O *EffectGlanternLift_construct(struct O *self, void *a) {
    Effect_construct(self, a);
    self->f10 = 0;
    self->vt = D_003B33C0;
    self->flags |= 1;
    self->flags &= 0xED;
    if (!(actor_get_flags(a) & 0x100000)) {
        self->f10 = Power_GlowOscillator_construct(FUN_0017c778(0x34), a, 0x832FA32, 8, 0x20, 1, 1, 0.3f);
    } else {
        FUN_00135208(self);
    }
    return self;
}
