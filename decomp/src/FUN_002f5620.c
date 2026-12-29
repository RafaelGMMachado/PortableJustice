#include "../include/common.h"

typedef struct { u8 pad00[0x70]; s32 active; } Part;
typedef struct {
    u8 pad000[0x488];
    s32 state;       /* 0x488 */
    u8 pad48C[4];
    s32 step;        /* 0x490 */
    u8 pad494[0x94];
    s32 f528;        /* 0x528 */
    u8 pad52C[0x24];
    Part *part;      /* 0x550 */
} Boss;

extern void FUN_002cbd38(Part *, f32, f32);

void FUN_002f5620(Boss *self)
{
    self->state = 6;
    self->step = 0;
    self->part->active = 1;
    self->f528 = 0;
    FUN_002cbd38(self->part, 1188.0f, 1.0f);
}
