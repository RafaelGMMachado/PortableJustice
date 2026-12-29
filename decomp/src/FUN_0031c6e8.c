#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
s32 clock_read(void);
extern s32 D_003FBF54;
f32 FUN_0031c6e8(void)
{
  f32 var_f1;
  s32 temp_v0;
  temp_v0 = clock_read() - D_003FBF54;
  if (temp_v0 >= 0)
  {
    var_f1 = (f32) temp_v0;
  }
  else
  {
    var_f1 = (f32) ((s32) ((temp_v0 & 1) | (((u32) temp_v0) >> 1)));
    var_f1 = 2.0f * var_f1;
  }
  return var_f1 * 0.0000033333333f;
}
