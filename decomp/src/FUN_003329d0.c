#include "../include/common.h"

typedef struct {
    char pad0[0x54];
    u16 f54;
    char pad56[2];
    u16 f58;
    u16 f5A;
    s32 f5C;
    s32 state;      /* 0x60 */
    char pad64[4];
    u64 f68;
    char pad70[8];
    u32 last;       /* 0x78 */
    u32 interval;   /* 0x7C */
    char pad80[0xB0 - 0x80];
    s32 fB0;        /* 0xB0 */
} Obj;

extern u32 D_003FA170;
extern void FUN_00335298(Obj *self);
extern void FUN_003285b0(Obj *self);
extern s32 FUN_00332418(Obj *self, u16 id, s32 flag);
extern void FUN_00335240(Obj *self);
extern void FUN_00328f20(Obj *self);

void FUN_003329d0(Obj *self) {
    if (self->state == 1 && self->interval < D_003FA170 - self->last) {
        FUN_00335298(self);
        self->last = D_003FA170;
        if (self->f58 == 0) {
            FUN_003285b0(self);
        }
        self->f5C = (self->f5C != 0) | (FUN_00332418(self, self->f58, 1) != 0);
        if ((self->f5A == self->f54 && !(self->f68 & 1)) || self->f54 == 1) {
            FUN_00335240(self);
        } else if (self->fB0 != 0) {
            FUN_00335240(self);
        }
    }
    FUN_00328f20(self);
}
