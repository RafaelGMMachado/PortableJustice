#include "../include/common.h"

typedef struct {
    char pad0[0x4D8];
    s32 x4D8;
    s32 x4DC;
    s32 x4E0;
    s32 x4E4;
    char pad4E8[0x620 - 0x4E8];
    s32 x620;
    s32 x624;
} Self;

f32 FUN_002ca018(Self *, s32);
s32 FUN_002ca3d0(Self *, s32);
void FUN_00119268(char *, s32, s32, s32);
void FUN_002c74c8(Self *);
void FUN_002c7120(Self *);
extern char D_003F9A78[];

void FUN_002c79c8(Self *self)
{
    if (!self->x4E4)
        return;
    if (self->x4D8 && !self->x4DC && !self->x4E0) {
        f32 d = FUN_002ca018(self, 3);

        if (d <= 480.0f && !self->x620) {
            self->x620 = 1;
            FUN_00119268(D_003F9A78, 1, 0, 0x800);
        }
        if (d <= 300.0f && FUN_002ca3d0(self, 3) < 60) {
            self->x4E4 = 0;
            self->x624 = 1;
            FUN_002c74c8(self);
        }
    }
    if (self->x4D8 && self->x4DC && !self->x4E0 && FUN_002ca018(self, 3) <= 300.0f) {
        self->x4E4 = 0;
        FUN_002c7120(self);
    }
    if (self->x4D8 && self->x4DC && self->x4E0 && FUN_002ca018(self, 3) <= 300.0f) {
        self->x4E4 = 0;
        FUN_002c7120(self);
    }
}
