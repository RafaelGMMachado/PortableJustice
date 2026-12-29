#include "../include/common.h"

typedef struct Self {
    char pad0[0x48C];
    s32 mode;           /* 0x48C */
    char pad490[0xC];
    s32 charge;         /* 0x49C */
} Self;

extern f32 D_003FBC8C;
extern f32 D_003FBC90;
extern f32 D_003FBC94;
extern struct { u32 seed; } D_003F7278;

extern void FUN_002e2d90(Self *);
extern void FUN_002e2eb8(Self *);
extern s32 FUN_002cc2a0(Self *);
extern void FUN_002e3008(Self *);
extern f32 FUN_002ca258(Self *);
extern s32 FUN_002cb948(Self *);
extern void FUN_002e29e0(Self *);
extern s32 FUN_00259e60(Self *, f32, f32, f32, f32);
extern s32 FUN_00259c60(Self *, f32, f32, f32, f32);
extern u32 FUN_00188c60(void *);
extern void FUN_002e34a8(Self *);
extern void FUN_002e3080(Self *);
extern s32 FUN_002cb710(f32);
extern s32 FUN_002ca338(Self *);
extern void FUN_002e33d0(Self *);

static inline u32 rnd16(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

/* Decide o ataque do inimigo. Nomes são hipóteses. */
void FUN_002e2af8(Self *self)
{
    switch (self->mode) {
    case 0:
        FUN_002e2d90(self);
        break;
    case 1:
        FUN_002e2eb8(self);
        break;
    }
    if (FUN_002cc2a0(self)) {
        FUN_002e3008(self);
        return;
    }
    if (D_003FBC90 < FUN_002ca258(self) || !FUN_002cb948(self)) {
        FUN_002e29e0(self);
        return;
    }
    if (self->charge) {
        self->charge = 0;
        if (FUN_00259e60(self, D_003FBC8C, 360.0f, 7.0f, 25.0f)) {
            FUN_002e3080(self);
            return;
        }
    }
    if (FUN_00259c60(self, D_003FBC8C * 5.0f * 0.125f, 360.0f, 7.0f, 25.0f)) {
        s32 r = (u16)(FUN_00188c60(self) % 100);

        if (r < 20)
            FUN_002e33d0(self);
        else if (r < 40)
            FUN_002e34a8(self);
        else
            FUN_002e3080(self);
    } else if (FUN_002cb710(0.6f)) {
        s32 a = FUN_002ca338(self);
        f32 dist = FUN_002ca258(self);

        if (a < 180 && dist < D_003FBC94) {
            if ((s32)(rnd16() % 100) < 50) {
                if ((s32)(rnd16() % 100) < 50)
                    FUN_002e33d0(self);
                else
                    FUN_002e34a8(self);
            }
        }
    }
}
