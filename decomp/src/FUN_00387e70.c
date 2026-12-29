#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef float f32;
typedef struct Obj { int a, b, c; void *vt; f32 f; s32 g; } Obj;
extern char D_003B7F00[];
Obj *PlayerState_construct_00388370(Obj *a0, Obj *a1);
Obj *PlayerStateLanding_construct_00387e70(Obj *arg0, Obj *arg1) {
    PlayerState_construct_00388370(arg0, arg1);
    arg0->vt = D_003B7F00;
    arg0->f = arg1->f;
    arg0->g = arg1->g;
    return arg0;
}
