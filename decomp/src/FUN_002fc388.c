#include "../include/common.h"

typedef struct Bits { u64 mode : 2; u64 timer : 16; u64 rest : 46; } Bits;
typedef struct Obj {
    char pad0[0x290];
    union { s64 raw; Bits b; } u;
} Obj;

void FUN_002fc388(Obj *self) {
    s32 t = ((s32)(self->u.raw >> 2) & 0xFFFF) - 1;

    self->u.b.timer = t;
    if ((u16)t == 0) {
        self->u.b.timer = 180;
        self->u.b.mode = 2;
    }
}
