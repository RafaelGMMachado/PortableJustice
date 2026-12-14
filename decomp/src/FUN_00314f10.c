#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

typedef struct Obj {
    u8 pad0[0x48C];
    s32 f48C;
    u8 pad490[0x14];
    s32 f4A4;
    s32 pad4A8;
    s32 prevState;      /* 0x4AC */
    s32 state;          /* 0x4B0 */
    s32 pad4B4;
    s32 f4B8;
    u8 pad4BC[4];
    s32 count;          /* 0x4C0 */
    u8 pad4C4[8];
    s32 f4CC;
    V3 vel;             /* 0x4D0 */
} Obj;

asm(".extern D_003F9E38, 4");

extern char D_003EB598[];
extern char D_003EB5A8[];
extern f32 D_003F9E38;
void FUN_002caaf0(void *self, s32 a);
s32 FUN_0011fe38(void *o, s32 force);
void FUN_002cae10(void *self, char *name);

static inline void set_state(Obj *self, s32 s)
{
    self->prevState = self->state;
    self->state = s;
    self->f4B8 = 0;
}

void FUN_00314f10(Obj *self)
{
    self->count++;
    if (self->f4A4 != 0) {
        self->f4A4 = 0;
        self->vel.x = self->vel.y = self->vel.z = 0.0f;
        if (self->count == 3) {
            self->count = 2;
        }
    }
    set_state(self, 3);
    self->f48C = 1;
    self->f4CC = 0;
    if (self->count == 3) {
        FUN_0011fe38(self, 1);
        self->count = 0;
        FUN_002cae10(self, D_003EB598);
        D_003F9E38 = 0.03f;
    } else {
        FUN_002cae10(self, D_003EB5A8);
        set_state(self, 4);
        if (self->count == 2) {
            D_003F9E38 = 0.02f;
        }
    }
    FUN_002caaf0(self, -1);
}
