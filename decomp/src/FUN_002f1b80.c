#include "../include/common.h"

typedef struct Self {
    char pad0[0x490];
    s32 timer;
    char pad494[0x4C0 - 0x494];
    s32 count;
} Self;

struct Seed { u32 s; };

extern struct Seed D_003F7278;
extern char D_003E8A08[];

extern s32 FUN_002ca338(Self *);
extern void FUN_002cae10(Self *, void *);
extern u32 FUN_00188c60(Self *);
extern void FUN_002f19f8(Self *);
extern void FUN_002eb990(Self *);

static inline u32 rnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

static inline s32 over(s32 t, s32 lim)
{
    return t > lim;
}

void FUN_002f1b80(Self *self)
{
    if (self->timer >= 0x50 && FUN_002ca338(self) < 0x1E) {
        FUN_002cae10(self, D_003E8A08);
        self->timer = 0;
        self->count++;
        if (self->count >= (s32)(FUN_00188c60(self) % 3U + 1)) {
            if ((s32)(rnd() % 100U) < 0x32) {
                FUN_002f19f8(self);
            } else {
                FUN_002eb990(self);
            }
        }
    }
    if (over(self->timer, 0x78)) {
        FUN_002f19f8(self);
    }
}
