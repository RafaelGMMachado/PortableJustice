#include "../include/common.h"

typedef struct {
    char pad0[0x54];
    u16 f54;
    char pad56[2];
    u16 f58;
    char pad5A[0x60 - 0x5A];
    s32 state;      /* 0x60 */
    char pad64[0x78 - 0x64];
    u32 last;       /* 0x78 */
    u32 interval;   /* 0x7C */
    char pad80[0xB0 - 0x80];
    s32 fB0;        /* 0xB0 */
    char padB4[0xBC - 0xB4];
    s32 fBC;        /* 0xBC */
} Obj;

extern u32 D_003FA170;
extern void FUN_00335298(Obj *self);
extern void FUN_003285b0(Obj *self);
extern void FUN_00332418(Obj *self, u16 id, s32 flag);
extern void FUN_00335240(Obj *self);
extern void FUN_00328f20(Obj *self);

void FUN_00332770(Obj *self) {
    if (self == 0 || self->fBC == 0) {
        return;
    }
    if (self->state == 1 && self->interval < D_003FA170 - self->last) {
        FUN_00335298(self);
        self->last = D_003FA170;
        if (self->f58 == 0) {
            FUN_003285b0(self);
        }
        FUN_00332418(self, self->f58, 1);
        if (self->f54 == 1 || self->fB0 != 0) {
            FUN_00335240(self);
        }
    }
    FUN_00328f20(self);
}
