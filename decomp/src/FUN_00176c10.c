#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
asm(".extern D_003F7BE7, 1");
asm(".extern D_003F7BE8, 4");
asm(".extern D_003F7BEC, 4");
extern s8 D_003F7BE7;
extern s32 D_003F7BE8;
extern s32 D_003F7BEC;
extern char D_003D0548[];
extern char D_003D0560[];
extern char D_003F7BF0[];
extern char D_005ADA00[];
extern s32 FUN_00176b68(void *);
extern void FUN_00350a48(void *, void *);
extern s32 *disc_find_file(void *, void *, s32 *, s32);
extern s32 FUN_00174f88(s32, void *);
extern void disc_read_start(void *, s32, void *, s32, s32);
extern void lib_strcpy(void *, void *);

void FUN_00176c10(void *arg)
{
  struct { void *a; s32 n; } r;
  s32 *p;
  s32 h;
  if (FUN_00176b68(arg) == 0)
  {
    FUN_00350a48(D_003D0548, arg);
    p = disc_find_file(arg, &r.a, &r.n, 0);
    if (p != 0)
    {
      h = FUN_00174f88(((r.n + 0x7FF) & ~0x7FF) | 0x100, D_003F7BF0);
      disc_read_start(arg, h, &D_003F7BE7, 0, 0);
      D_003F7BE8 = h;
      D_003F7BEC = r.n;
      lib_strcpy(D_005ADA00, arg);
    }
    else
    {
      FUN_00350a48(D_003D0560, arg);
      *p = 0;
    }
  }
}
