#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Target {
    char pad0[0x168];
    s32 unk168;
} Target;

typedef struct Obj {
    char *actor;
    char pad4[0x14];
    Target *target;
    s32 unk1C;
    char pad20[4];
    struct {
        u32 lo : 4;
        u32 mid : 3;
        u32 rest : 25;
    } bits;
} Obj;

extern struct { u32 seed; } D_003F7278;

extern void FUN_001e4670(Obj *);
extern void FUN_001e45b0(Obj *);
extern void FUN_001e45f8(Obj *);
extern void FUN_001e4628(Obj *);
extern void *FUN_001e4780(Obj *);
extern void FUN_001ce040(char *, void *, s32);
extern void PlayerStateAttack_v1(char *);

static inline f32 frand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * (1.0f / 65536.0f);
}

void PlayerBotStateAttack_v1(Obj *self)
{
    char *hud;

    self->unk1C = 0;
    self->bits.lo = 0;
    self->bits.mid = 0;
    if (frand() < 0.75f) {
        FUN_001e4670(self);
    } else if (frand() < 0.65f) {
        if (frand() > 0.5f) {
            FUN_001e45b0(self);
        } else {
            FUN_001e45f8(self);
        }
    } else {
        FUN_001e4628(self);
    }
    self->target->unk168 -= self->bits.mid;
    hud = self->actor + 0x4E8;
    FUN_001ce040(hud, FUN_001e4780(self), 0);
    PlayerStateAttack_v1(self->actor + 0x4E8);
}
