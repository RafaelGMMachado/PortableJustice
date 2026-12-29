#include "../include/function_names.h"
#include "../include/common.h"

struct Obj {
    char p0[4];
    s16 f4;
    char p6[2];
    f32 f8;
    f32 fC;
    u8 f10;
    u8 f11;
    char p12[2];
    f32 f14;
    char p18[0x10];
    s32 f28;
    char p2C[0x14];
    union {
        u64 q;
        struct {
            char p[4];
            s16 h;
            char pad;
            u8 b;
        } s;
    } f40;
    u8 f48;
    char p49[7];
    u64 f50;
};

extern void FUN_00195fe8(struct Obj *);
extern void FUN_00196008(struct Obj *);
extern void FUN_00182440(struct Obj *);

void GameObject_v22(struct Obj *self) {
    FUN_00196008(self);
    self->f40.s.h = 1;
    self->f40.q = self->f40.q & ((((((u64)0xFFFC << 16) | 0xFFFF) << 16) | 0xFFFF) << 16 | 0xFFFF);
    self->f4 = 0;
    self->f40.s.b = 0;
    self->f48 = 0;
    self->f8 = 24.0f;
    self->fC = 72.0f;
    self->f10 = 0x19;
    self->f11 = 0x49;
    self->f14 = 1.0f;
    self->f50 = (((u64)0x8000 << 17) | 0x8000) * 2;
    FUN_00195fe8(self);
    if (self->f28 == 0)
        FUN_00182440(self);
}
