#include "../include/function_names.h"
typedef struct {
    char pad_000[0xE8];
    int state;
    char pad_0EC[0xFC - 0xEC];
    int ready;
} Obj;

extern int FUN_00181f50(Obj *self, int arg);
extern void FUN_00300c78(Obj *self);
extern void FUN_002fe9c0(Obj *self);
extern void FUN_002fe828(Obj *self);

void boss_TheKeyPortal_v23(Obj *self)
{
    if (self->state == 4) {
        if (!FUN_00181f50(self, 600)) {
            return;
        }
    }
    if (!self->ready) {
        FUN_00300c78(self);
    }
    FUN_002fe9c0(self);
    FUN_002fe828(self);
}
