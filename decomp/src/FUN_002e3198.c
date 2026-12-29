#include "../include/common.h"

typedef struct { u8 pad000[0x48C]; s32 state; } Boss;

extern char D_003E80E0[];
extern f32 D_003FBCA0;

extern void FUN_002cae10(Boss *, char *);
extern void FUN_002cb9c8(Boss *, f32, f32);

void FUN_002e3198(Boss *self)
{
    self->state = 2;
    FUN_002cae10(self, D_003E80E0);
    FUN_002cb9c8(self, D_003FBCA0, 1.5f);
}
