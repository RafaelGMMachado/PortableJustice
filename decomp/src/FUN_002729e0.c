#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VE;

typedef struct {
    VE *vtbl;
} VObj;

typedef struct {
    char pad000[0x58];
    /* 0x58 */ u64 flags;
    char pad060[0x2C];
    /* 0x8C */ s32 f8C;
    char pad090[0x2C];
    /* 0xBC */ s32 hBC[1];
} Obj;

extern void FUN_00273698(Obj *, s32);
extern void FUN_00273650(Obj *, s32);
extern void *handle_target(void *);
extern void FUN_0013c8e8(void *);

#define VCALL(o, off) ({ VObj *o_ = (o); VE *e_ = (VE *)((char *)o_->vtbl + (off)); e_->f((char *)o_ + e_->d); })

void ButtonPressMiniGame_v34(Obj *self, s32 n)
{
    if (n < 0) {
        FUN_00273698(self, (s32)self->flags & 1);
        FUN_00273650(self, 0);
        FUN_00273650(self, 1);
        self->flags &= ~(u64)1024;
        if (handle_target(self->hBC)) {
            VCALL((VObj *)VCALL((VObj *)handle_target(self->hBC), 0x150), 0x60);
        }
    } else {
        self->f8C += n;
        self->flags |= 1024;
        if (handle_target(self->hBC)) {
            FUN_0013c8e8(handle_target(self->hBC));
        }
    }
}
