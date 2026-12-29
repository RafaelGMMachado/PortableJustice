#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003FAA60, 4");
extern s32 D_003FAA60;

struct VE { s16 d; s16 i; void *f; };

typedef struct {
    struct VE *vt;
    s32 f04;
    u32 flags;
    s32 f0C;
} Obj;

typedef void (*PFN)(void *, s32, s32);

static inline s32 isSet(s32 v)
{
    return v != 0;
}

s32 NoScriptAction_v6(Obj *self, s32 arg, s32 bits)
{
    s32 changed = 0;

    if (bits & 8) {
        self->flags |= 8;
        changed = 1;
    } else if (bits & 0x10) {
        self->flags |= 0x10;
        changed = 1;
    } else if (bits & 0x20) {
        self->flags |= 0x20;
        changed = 1;
    } else if (bits & 0x400000) {
        self->flags |= 0x400000;
    } else if (bits & 2) {
        self->flags = (self->flags & ~0x245u) | 2;
    } else if (bits & 1) {
        if (!(D_003FAA60 & 0x400))
            self->flags = (self->flags & ~0x246u) | 1;
    } else if (bits & 4) {
        if (!(D_003FAA60 & 0x400))
            self->flags = (self->flags & ~0x243u) | 4;
    } else if (bits & 0x200) {
        if (!(D_003FAA60 & 0x400))
            self->flags = (self->flags & ~0x47u) | 0x200;
    } else if (bits & 0x40) {
        if (!(D_003FAA60 & 0x400))
            self->flags = (self->flags & ~0x207u) | 0x40;
    }
    if (isSet(changed)) {
        struct VE *e;
        self->f0C = 0;
        e = (struct VE *)((char *)self->vt + 0x28);
        ((PFN)e->f)((char *)self + e->d, arg, changed);
    }
    return 1;
}
