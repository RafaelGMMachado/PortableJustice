#include "../include/common.h"

typedef struct {
    char pad0[0x58];
    u16 frame;
    u16 next;
    char pad5C[4];
    s32 f60;
    char pad64[0xC];
    s64 flags;
    char pad78[0x38];
    s32 fB0;
} Obj335250;

extern void FUN_00335298(Obj335250 *);

void FUN_00335250(Obj335250 *self) {
    self->fB0 = 0;
    self->f60 = 1;
    self->flags |= 1;
    if (self->frame == self->next) {
        FUN_00335298(self);
    }
}
