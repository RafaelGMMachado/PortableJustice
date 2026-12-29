#include "../include/function_names.h"
typedef int s32;
typedef unsigned int u32;
typedef struct Obj { char p0[8]; u32 flags; } Obj;

void NoScriptAction_v7(Obj *self, s32 unused, s32 mask)
{
    if (mask & 2) {
        goto clear;
    }
    if (!(mask & 1)) {
        if (mask & 0x204) {
            goto clear;
        }
        if (mask & 0x40) {
        clear:
            self->flags &= ~0x246;
            self->flags |= 1;
        }
    }
    if (mask & 8) {
        self->flags &= ~8;
    }
    if (mask & 0x10) {
        self->flags &= ~0x10;
    }
    if (mask & 0x20) {
        self->flags &= ~0x20;
    }
    if (mask & 0x400000) {
        self->flags &= ~0x400000;
    }
    if (self->flags == 0) {
        self->flags = 1;
    }
}
