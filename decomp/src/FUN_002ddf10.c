/* FUN_002ddf10: avanca os contadores por quadro. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct Obj { u8 p0[0x490]; s32 a; s32 b; u8 p498[0x40]; s32 c; u8 p4DC[0x24]; s32 d; } Obj;

extern void FUN_00183178(Obj *);

void FUN_002ddf10(Obj *self) {
    self->a++;
    self->b++;
    if (self->c >= 0) self->c++;
    if (self->d >= 0) {
        if (++self->d == 7) {
            FUN_00183178(self);
            self->d = -1;
        }
    }
}
