#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
s32 lib_memmove(s32, s32, s32);
s32 lib_strlen(s32);
s32 lib_strncmp(s32, s32, s32);
s32 FUN_00175228(s32 arg0, s32 arg1)
{
  s32 temp_s0;
  int new_var;
  s32 temp_s1;
  new_var = 1;
  if (lib_strncmp(arg0, arg1, lib_strlen(arg1)) != 0)
  {
    return 0;
  }
  temp_s1 = arg0 + lib_strlen(arg1);
  temp_s0 = lib_strlen(arg0);
  lib_memmove(arg0, temp_s1, temp_s0 - (lib_strlen(arg1) - new_var));
  return 1;
}
