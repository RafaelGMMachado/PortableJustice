#include "../include/common.h"

typedef struct {
    char pad0[0x58];
    u16 frame;
    u16 next;
} Obj3352D0;

void FUN_003352d0(Obj3352D0 *self, u16 n) {
    self->frame = n;
    self->next = n;
}
