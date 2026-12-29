#include "../include/common.h"

typedef struct {
    char pad0[0x58];
    u16 frame;
} Obj3323;

extern void FUN_00332348(Obj3323 *, u16, s32);

void FUN_003323c8(Obj3323 *self) {
    FUN_00332348(self, self->frame + 1, 1);
}
