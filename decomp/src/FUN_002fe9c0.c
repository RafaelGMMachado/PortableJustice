#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Obj {
    u8 pad0[0xE8];
    u32 state;          /* 0xE8 */
    u8 padEC[0x104 - 0xEC];
    s32 pending;        /* 0x104 */
    void *fx;           /* 0x108 */
} Obj;

extern void FUN_002feab8(Obj *);
extern void FUN_002ff0b0(Obj *);
extern void FUN_002ff798(Obj *);
extern void FUN_002ffa00(Obj *);
extern void FUN_00300210(Obj *);
extern void *lump_get_entry(void *, void *, s32);
extern void *FUN_001a43f8(void *, void *, f32);
extern void FUN_001a36b8(void *);

asm(".extern D_003F9CC8, 4");
asm(".extern D_003F9CCC, 4");
asm(".extern D_003F9CD0, 4");
extern s8 D_003E96E8[];
extern void *D_003F9CC8;
extern void *D_003F9CCC;
extern void *D_003F9CD0;

void FUN_002fe9c0(Obj *self) {
    void *name = 0;
    void *fx;

    switch (self->state) {
    case 0:
        name = D_003F9CC8;
        FUN_002feab8(self);
        break;
    case 1:
        name = D_003F9CC8;
        FUN_002ff0b0(self);
        break;
    case 2:
        name = D_003F9CCC;
        FUN_002ffa00(self);
        break;
    case 3:
        name = D_003F9CD0;
        FUN_00300210(self);
        break;
    case 4:
        name = D_003F9CC8;
        FUN_002ff798(self);
        break;
    }
    if (self->pending != 0 && name != 0) {
        fx = FUN_001a43f8(lump_get_entry(D_003E96E8, name, 1), self, 1.0f);
        self->fx = fx;
        FUN_001a36b8(fx);
        self->pending = 0;
    }
}
