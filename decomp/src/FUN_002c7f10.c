#include "../include/common.h"

typedef struct {
    u8 pad000[0x4D4];
    s32 next;        /* 0x4D4 */
    u8 pad4D8[4];
    s32 a;           /* 0x4DC */
    s32 b;           /* 0x4E0 */
    s32 busy;        /* 0x4E4 */
} Boss;

extern s32 FUN_002c7f68(Boss *, s32, s32);
extern s32 FUN_002c58a8(Boss *, s32);

void FUN_002c7f10(Boss *self)
{
    if (FUN_002c7f68(self, 0, 5)) {
        self->next = -1;
        self->b = 1;
        self->busy = 1;
        FUN_002c58a8(self, 5);
    }
}
