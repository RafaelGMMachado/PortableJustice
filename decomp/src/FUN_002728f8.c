#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj {
    char pad0[0x58];
    s64 flags;
    char pad60[0x2C];
    s32 f8C;
    char pad90[0xC];
    s32 f9C;
    char padA0[8];
    s32 fA8;
    char padAC[0x10];
    char fBC[8];
} Obj;

extern void *FUN_00184158(s32);
extern void handle_set(char *, void *);
extern void FUN_00181f50(Obj *, s32);
extern s64 actor_get_flags(Obj *);
extern void FUN_00273820(Obj *, s32);
extern void FUN_00273698(Obj *, s32);
extern void FUN_00272ed8(Obj *);
extern void FUN_00273260(Obj *);

static inline void *Obj_find(Obj *self)
{
    if (self->fA8 != 0)
        return FUN_00184158(self->fA8);
    return 0;
}

void ButtonPressMiniGame_v23(Obj *self)
{
    void *t;

    if (self->f9C != 0) {
        t = Obj_find(self);
        if (t != 0)
            handle_set(self->fBC, t);
        self->f9C = 0;
    }
    if (self->f8C != 0) {
        self->f8C--;
        return;
    }
    if (self->flags & 0x400) {
        FUN_00181f50(self, 600);
        if (actor_get_flags(self) & 0x10) {
            if ((self->flags & 1) != (s64)0) {
                if (!(self->flags & 0x3C)) {
                    FUN_00273820(self, 1);
                    FUN_00273698(self, 1);
                } else {
                    FUN_00272ed8(self);
                }
            } else {
                FUN_00273260(self);
            }
        }
    }
}
