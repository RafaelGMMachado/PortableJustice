#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct { u8 a[8]; s32 b; } T12;
typedef struct Obj { void *vt; char p4[0xC]; u8 f10; char p11[0x47]; s16 f58; } Obj;
extern char D_003B5DC8[];

void GameObject_construct_00188550(Obj *, s32, T12 *, s32);
s64 actor_get_flags(Obj *);
void FUN_00188fd0(Obj *, s64);
void FUN_00181ce8(Obj *);

Obj *Fire_construct(Obj *arg0, T12 *arg1) {
    T12 sp0;

    sp0 = *arg1;
    GameObject_construct_00188550(arg0, 0, &sp0, 0);
    arg0->vt = D_003B5DC8;
    FUN_00188fd0(arg0, actor_get_flags(arg0) | 0x04000200);
    arg0->f10 = 0xF0;
    FUN_00181ce8(arg0);
    arg0->f58 = 0x64;
    return arg0;
}
