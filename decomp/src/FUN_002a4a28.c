#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj {
    char pad0[0x180];
    s32 handle;
    char pad184[0x10];
    s32 f194;
    char pad198[8];
    s32 f1A0;
    s32 f1A4;
    s16 f1A8;
} Obj;
s32 FUN_002a4970(Obj *self);
void handle_set(s32 *h, void *obj);

void FUN_002a4a28(Obj *self, void *target, s32 arg) {
    if (FUN_002a4970(self) < 2) {
        handle_set(&self->handle, target);
        self->f1A4 = arg;
        self->f194 = 1;
        self->f1A0 = 0;
        self->f1A8 = 1;
    }
}
