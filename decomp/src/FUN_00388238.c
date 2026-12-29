#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct Obj {
    void *vt; s32 f4; s64 f8;
    s32 f10, f14, f18, f1c, f20;
    u8 f24; char pad[3];
    f32 f28, f2c;
} Obj;
extern char D_003C3088[];
Obj *IModel_construct_003884c0(Obj *);

Obj *StandardModel_construct_00388238(Obj *arg0, Obj *arg1) {
    IModel_construct_003884c0(arg0);
    asm("");
    arg0->vt = D_003C3088;
    arg0->f8 = arg1->f8;
    arg0->f10 = arg1->f10;
    arg0->f14 = arg1->f14;
    arg0->f18 = arg1->f18;
    arg0->f1c = arg1->f1c;
    arg0->f20 = arg1->f20;
    arg0->f24 = arg1->f24;
    arg0->f28 = arg1->f28;
    arg0->f2c = arg1->f2c;
    return arg0;
}
