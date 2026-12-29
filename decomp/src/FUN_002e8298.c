#include "../include/common.h"

typedef struct Self {
    char pad0[0x488];
    s32 timer;          /* 0x488 */
    char pad48C[0x18];
    s32 busy;           /* 0x4A4 */
    char pad4A8[0x14];
    s32 frame;          /* 0x4BC */
    char pad4C0[8];
    s32 pattern;        /* 0x4C8 */
    char pad4CC[8];
    s32 endFrame;       /* 0x4D4 */
} Self;

extern char D_003E8390[];
extern f32 D_003FBCC4;
extern struct { u32 seed; } D_003F7278;

extern s32 FUN_002cb4b0(Self *);
extern s32 FUN_002cb490(Self *);
extern void FUN_002cae10(Self *, char *);
extern void FUN_002e8128(Self *);
extern f32 FUN_002cb830(Self *);
extern f32 FUN_002ca258(Self *);
extern void FUN_002e8df8(Self *);
extern void FUN_002e8960(Self *);
extern void FUN_002e8fd0(Self *);
extern void FUN_002e7a30(Self *);
extern void FUN_002e77e0(Self *);

static inline u32 rnd16(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

/* Escolhe o próximo ataque ao fim da animação. Nomes são hipóteses. */
void FUN_002e8298(Self *self)
{
    if (self->busy) {
        if (FUN_002cb4b0(self) || FUN_002cb490(self))
            FUN_002cae10(self, D_003E8390);
        if (self->frame == 0x5A)
            FUN_002e8128(self);
        return;
    }
    if (self->frame == self->endFrame) {
        self->timer = 0;
        if ((s32)(rnd16() % 100) < 50) {
            s32 old = self->pattern;
            f32 dist;

            if ((s32)(rnd16() % 100) < 33)
                self->pattern = (self->pattern + 1) % 3;
            else
                self->pattern = (self->pattern + 2) % 3;
            if (FUN_002cb830(self) < 0.5f && old != 2 && (s32)(rnd16() % 100) < 30) {
                self->pattern = 2;
                FUN_002e7a30(self);
                return;
            }
            dist = FUN_002ca258(self);
            if (self->pattern == 0) {
                if (!(dist <= D_003FBCC4))
                    FUN_002e8df8(self);
                else
                    FUN_002e8960(self);
            } else if (self->pattern == 1) {
                if (dist <= D_003FBCC4)
                    FUN_002e8960(self);
                else
                    FUN_002e8fd0(self);
            } else if (self->pattern == 2) {
                FUN_002e7a30(self);
            }
            return;
        }
    }
    if (FUN_002cb490(self)) {
        self->timer = 0;
        FUN_002e77e0(self);
    }
}
