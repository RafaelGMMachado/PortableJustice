/* Sorteia uma das duas animações (50% cada) e registra qual foi. */
#include "../include/common.h"

typedef struct Self {
    char pad0[0x48C];
    s32 state;
    char pad490[0x498 - 0x490];
    s32 alt;
} Self;

typedef struct { u32 seed; } Rng;

extern Rng D_003F7278;
extern char D_003E80C0[];
extern char D_003E80D0[];
extern void FUN_002e5930(Self *);
extern void FUN_002cae10(Self *, char *);

static inline u32 rnd(u32 n)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (D_003F7278.seed >> 16) % n;
}

void FUN_002e2e10(Self *self)
{
    FUN_002e5930(self);
    self->state = 1;
    if ((s32)rnd(100) < 50) {
        FUN_002cae10(self, D_003E80C0);
        self->alt = 1;
    } else {
        FUN_002cae10(self, D_003E80D0);
        self->alt = 0;
    }
}
