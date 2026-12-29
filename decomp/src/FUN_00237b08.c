#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 {
    f32 x;
    f32 y;
    f32 z;
} V3;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void (*f)(void *, s32);
} VEntry;

typedef struct Obj {
    u8 pad0[0x2C];
    VEntry *vt; /* 0x2C */
    s32 state;  /* 0x30 */
} Obj;

extern char D_003DF190[];
extern void debug_print(s32, const char *, ...);
extern void FUN_00237be8(Obj *);
extern void FUN_00238230(Obj *);
extern void FUN_002383e8(Obj *);
extern void FUN_00238428(Obj *);

void SpellRainingArrows_v4(Obj *self, BYREF_PARAM(V3, v))
{ BYREF_LOCAL(V3, v)
    switch (self->state) {
    case 0:
        FUN_00237be8(self);
        break;
    case 1:
        FUN_00238230(self);
        break;
    case 2:
        FUN_002383e8(self);
        break;
    case 3:
        FUN_00238428(self);
        break;
    default:
        debug_print(0x800, D_003DF190);
        if (self)
            self->vt[1].f((u8 *)self + self->vt[1].d, 3);
        break;
    }
}
