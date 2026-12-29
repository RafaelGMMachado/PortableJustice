/* FUN_0030c458: avanca o estado 0..4 e marca o quadro. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct Obj { u8 p0[0x110]; s32 state; u8 p114[4]; s64 since; } Obj;

extern s32 D_003F736C;

void FUN_0030c458(Obj *self) {
    switch (self->state) {
    case 0: self->state = 1; break;
    case 1: self->state = 2; break;
    case 2: self->state = 3; break;
    case 3: self->state = 4; break;
    }
    self->since = D_003F736C;
}
