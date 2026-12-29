#include "../include/common.h"

typedef struct Obj {
    char pad0[0x490];
    s32 f490;
    char pad494[0x10];
    s32 f4A4;
} Obj;
s32 FUN_002de670(Obj *self);
void FUN_002da6a0(Obj *self);

void FUN_002da640(Obj *self) {
    if (FUN_002de670(self) == 0) {
        if (self->f490 >= 480) {
            FUN_002da6a0(self);
        } else if (self->f4A4 == 1) {
            FUN_002da6a0(self);
        }
    }
}
