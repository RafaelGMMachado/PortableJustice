#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { u8 pad000[0x4B8]; s32 phase; } Boss;

extern void FUN_002caaf0(Boss *, s32);
extern s64 actor_get_flags(Boss *);
extern void FUN_00188fd0(Boss *, s64);

void FUN_00313f98(Boss *self)
{
    if (self->phase == 1) {
        FUN_002caaf0(self, -1);
        FUN_00188fd0(self, actor_get_flags(self) | 0x800000);
    }
}
