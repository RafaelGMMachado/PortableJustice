#include "../include/common.h"

typedef struct {
    char pad0[0x52];
    u16 h52;
    char pad54[0x14];
    s64 f68;
    s64 f70;
} Obj329AF8;

void FUN_00329af8(Obj329AF8 *self, s64 a, s64 b) {
    self->f68 = a;
    self->f70 = b;
    if (a == 0 && b == 0) {
        self->h52 = 0;
    }
}
