#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern u8 D_003F5A81[];
extern s8 D_005CD920[];
extern s32 lib_strcmp(s8 *, s8 *);
extern void lib_strcpy(s8 *, void *);
extern s32 lib_strlen(s8 *);
extern void FUN_0017a110(s8 *, s8 *, s32);

static inline s32 low(s32 c)
{
  return (D_003F5A81[c] & 1) ? c + 0x20 : c;
}

s32 FUN_0017a030(void *arg)
{
  s8 buf[0x100];
  s8 *p;
  lib_strcpy(buf, arg);
  p = buf;
  if (*p != 0)
  {
    do
    {
      *p = low(*p);
      p++;
    } while (*p != 0);
  }
  p = D_005CD920;
  if (*p != 0)
  {
    do
    {
      if (lib_strcmp(p, buf) == 0)
        return (p + lib_strlen(p))[1];
      p += lib_strlen(p) + 2;
    } while (*p != 0);
  }
  FUN_0017a110(p, buf, 0);
  return 0;
}
