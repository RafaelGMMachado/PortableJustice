#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    u8 pad000[0x180];
    s32 target;      /* 0x180 */
    u8 pad184[0x10];
    s32 active;      /* 0x194 */
    u8 pad198[8];
    s32 timer;       /* 0x1A0 */
    s32 arg;         /* 0x1A4 */
    s16 mode;        /* 0x1A8 */
} Obj;

extern void handle_set(s32 *, void *);

void FUN_002a4920(Obj *self, void *target, s32 arg)
{
    handle_set(&self->target, target);
    self->active = 1;
    self->arg = arg;
    self->mode = 2;
    self->timer = 0;
}
