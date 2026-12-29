#include "../include/common.h"

typedef struct Self {
    char pad0[0x488];
    s32 f488;               /* 0x488 */
    char pad48C[0x4A4 - 0x48C];
    s32 f4A4;               /* 0x4A4 */
    s32 f4A8;
    s32 state;              /* 0x4AC */
    s32 prev;               /* 0x4B0 */
    char pad4B4[0x4BC - 0x4B4];
    s32 time;               /* 0x4BC */
    char pad4C0[0x4D4 - 0x4C0];
    s32 wait;               /* 0x4D4 */
} Self;

extern char D_003E8390[];
extern char D_003E8400[];
extern char D_003E8418[];
extern char D_003E8430[];
extern struct { u32 seed; } D_003F7278;
extern void FUN_002cb4d0(Self *self);
extern void FUN_002cae10(Self *self, char *name);
extern void FUN_002e7ea0(Self *self);

static inline s32 rnd(u32 n)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (D_003F7278.seed >> 16) % n;
}

static inline void set_state(Self *self, s32 state)
{
    self->time = 0;
    self->prev = self->state;
    self->state = state;
}

void FUN_002e8128(Self *self)
{
    set_state(self, 5);
    FUN_002cb4d0(self);
    if (rnd(100) < 30) {
        if (self->f4A4 == 0) {
            FUN_002cae10(self, D_003E8390);
            self->f4A4 = 1;
        } else {
            FUN_002e7ea0(self);
        }
    } else {
        self->f4A4 = 0;
        self->f488 = 1;
        if (rnd(100) < 50) {
            if (rnd(100) < 50) {
                FUN_002cae10(self, D_003E8400);
                self->wait = 35;
            } else {
                FUN_002cae10(self, D_003E8418);
                self->wait = 35;
            }
        } else {
            FUN_002cae10(self, D_003E8430);
            self->wait = 40;
        }
    }
}
