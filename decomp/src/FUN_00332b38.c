#include "../include/common.h"

typedef struct Self {
    char p0[0x54];
    u16 count;          /* 0x54 */
    char p56[4];
    u16 index;          /* 0x5A */
    u32 busy;      /* 0x5C */
    s32 mode;           /* 0x60 */
    char p64[0xC];
    u64 flags;          /* 0x70 */
} Self;

extern s32 FUN_003289e8(Self *, s32);
extern void FUN_00334b58(Self *, s32);
extern void FUN_00332028(Self *, u16);
extern void FUN_00332418(Self *, u16, s32);

static __inline__ u64 busy_of(Self *s) { return s->busy; }

s32 FUN_00332b38(Self *self, s32 a1)
{
    s32 r;
    s32 t;

    self->busy = 0;
    if (a1 == 0) {
        return 0;
    }
    t = FUN_003289e8(self, a1);
    if (t != 0) {
        FUN_00334b58(self, t);
    }
    if (self->flags & 4) {
        self->busy = 1;
        self->flags |= 1;
    }
    if ((self->flags & 2) && self->index < self->count) {
        FUN_00332028(self, self->index);
        if (self->mode == 0) {
            FUN_00332418(self, self->index, 1);
        }
        self->busy = 1;
    }
    r = 0;
    if (busy_of(self) || self->mode == 1) {
        r = 1;
    }
    return r;
}
