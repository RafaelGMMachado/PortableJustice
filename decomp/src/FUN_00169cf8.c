#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef struct V3 { s32 x; s32 y; s32 z; } V3;
asm(".extern D_003F78BF, 1");
asm(".extern D_003F7980, 1");
asm(".extern D_003FABF8, 4");
extern s8 D_003F78BF;
extern s8 D_003F789E;
extern s8 D_003F6F38;
extern s32 D_003F7870;
extern s8 D_003F7980;
extern void *D_003FABF8;
extern u16 D_00575BC8[];
extern V3 D_00575AC8;
extern s32 FUN_0010a8b0(void *);
extern s32 FUN_0019a250(void);
extern void FUN_001485d0(void *, void *);

void FUN_00169cf8(BYREF_PARAM(V3, pos), void *arg1)
{ BYREF_LOCAL(V3, pos)
  if (D_003F78BF == 0 && D_003F789E == 0 && FUN_0010a8b0(D_003FABF8) == 0 && D_003F6F38 == 0 && D_003F7870 == 0 && FUN_0019a250() == 0)
  {
    D_003F7980 = 5;
    FUN_001485d0(D_00575BC8, arg1);
    D_00575AC8 = pos;
  }
}
