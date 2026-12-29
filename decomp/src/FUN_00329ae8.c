#include "../include/common.h"

typedef struct {
    char pad0[0x58];
    s64 f58;
    s64 f60;
} Obj329AE8;

void FUN_00329ae8(Obj329AE8 *self, s64 a, s64 b) {
    self->f58 = a;
    self->f60 = b;
}
