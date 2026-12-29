#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VT { char p0[0x18]; s16 adj; s16 pad; s32 (*fn)(void *, s32); } VT;
typedef struct Obj2C { char p[0x2C]; VT *vt; } Obj2C;
typedef struct Cls { struct { char p[0x3F0]; s32 f; } *vt; } Cls;

Obj2C *FUN_001d2720(Cls *);

s32 PlayerStateCasting_v5(Cls *arg0, s32 arg1) {
    Obj2C *o;
    VT *vt;

    if ((arg1 == 2) || ((arg1 == 6) && (arg0->vt->f != 0))) {
        return 0;
    }
    if (FUN_001d2720(arg0) != 0) {
        o = FUN_001d2720(arg0);
        vt = o->vt;
        return vt->fn((char *)o + vt->adj, arg1);
    }
    return 1;
}
