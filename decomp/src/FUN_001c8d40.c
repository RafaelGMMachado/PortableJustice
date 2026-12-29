#include "../include/common.h"

typedef struct { s32 id; u8 pad04[0x1C]; } Slot;
typedef struct { u8 pad00[0xAC]; s8 count; u8 padAD[3]; Slot slot[1]; } Obj;

s32 FUN_001c8d40(Obj *self, s32 id)
{
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (self->slot[i].id == id)
            return 1;
    }
    return 0;
}
