#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 {
    f32 x;
    f32 y;
    f32 z;
} V3;

typedef struct Obj {
    u8 pad0[0x30];
    s32 state; /* 0x30 */
} Obj;

extern void FUN_00241978(Obj *);
extern void FUN_00241c38(Obj *);
extern void FUN_00241e20(Obj *);
extern void FUN_002421c0(Obj *);

void SpellBirdOfPrey_v4(Obj *self, BYREF_PARAM(V3, v))
{ BYREF_LOCAL(V3, v)
    switch (self->state) {
    case 0:
        FUN_00241978(self);
        break;
    case 1:
        FUN_00241c38(self);
        break;
    case 2:
        FUN_00241e20(self);
        break;
    case 3:
        FUN_002421c0(self);
        break;
    }
}
