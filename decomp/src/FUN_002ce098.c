/* Hypothesis: per-frame AI step; when in range picks one of 3 attacks, when far picks
 * a random action every 180 frames. */
#include "../include/common.h"

typedef struct Self {
    char pad0[0x534];
    f32 range;             /* 0x534 */
    s32 prev;              /* 0x538 */
    s32 cur;               /* 0x53C */
    s32 timer;             /* 0x540 */
} Self;

extern s32 FUN_002cb490(Self *);
extern void FUN_002cb4d0(Self *);
extern void FUN_002ca790(Self *, s32, s32);
extern f32 FUN_002ca258(Self *);
extern s32 FUN_002ca338(Self *);
extern u32 FUN_00188c60(Self *);
extern void FUN_002cb3a8(Self *, s32);
extern void FUN_002d1c68(Self *);
extern void FUN_002ce218(Self *, s32);

static inline s32 elapsed(Self *self, s32 n)
{
    return self->timer > n;
}

void FUN_002ce098(Self *self)
{
    f32 d;

    if (FUN_002cb490(self) != 0) {
        FUN_002cb4d0(self);
        FUN_002ca790(self, 3, 0);
    }
    self->timer++;
    d = FUN_002ca258(self);
    if (d < self->range) {
        if (self->timer >= 100 && FUN_002ca338(self) < 20) {
            s32 v = self->prev + (FUN_00188c60(self) & 1);

            v = (v + 1) % 3;
            self->timer = 0;
            self->cur = v;
            self->prev = v;
            FUN_002cb3a8(self, v);
        }
    } else if (elapsed(self, 180)) {
        if (d > 120.0f) {
            s32 r = (u16)(FUN_00188c60(self) % 100);

            if (r < 40) {
                FUN_002d1c68(self);
            } else if (r < 70) {
                FUN_002ce218(self, 1);
            } else {
                FUN_002ca790(self, 3, 0);
                self->timer = 0;
            }
        } else {
            FUN_002ca790(self, 3, 0);
        }
    }
}
