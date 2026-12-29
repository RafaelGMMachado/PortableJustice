#include "../include/common.h"

typedef struct {
    char pad00[0x5C];
    s32 pick;
    s32 start;
} Self;

extern u32 D_003F7278;
extern s32 D_003F736C;
extern s32 FUN_002e1a10(Self *, s32, s32);

static inline u32 lcg(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

s32 FUN_002e1878(Self *self, s32 btn, s32 slot, s32 level)
{
    s32 step = 45;
    s32 period = step * 16;
    s32 t = (D_003F736C - self->start) % period;

    asm("" : : "r"(btn));
    if ((t == 0 && btn == 0 && slot == 0) || self->pick == -1)
        self->pick = (lcg() & 1) + 4;
    if (FUN_002e1a10(self, btn, slot)) {
        switch (level) {
        case 1:
            if (btn == 3 || btn == 6) {
                if (slot != 3 && slot != 4 && slot != 6 && slot != 7)
                    return 0;
                return 1;
            }
            break;
        case 2:
        case 3:
        case 4:
            if (t / step == slot && btn != self->pick && btn != self->pick - 1 && t % step == 0)
                return 1;
            break;
        }
    }
    return 0;
}
