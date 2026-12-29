#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
s32 Trigger_v28(void *arg0, u8 *arg1)
{
  u8 *var_a3;
  u8 *temp_v0;
  s32 var_a2;
  s32 temp_word;
  u8 temp_value;
  arg1 = arg1;
  var_a3 = arg1;
  temp_word = *((s32 *) (((u8 *) arg0) + 0x80));
  *((s32 *) arg1) = temp_word;
  arg1 = arg1 + 4;
  var_a2 = 0;
  do
  {
    if (arg1)
    {
      temp_v0 = ((u8 *) arg0) + (var_a2 * 4);
      var_a2 += 1;
      temp_value = *((u8 *) (temp_v0 + 0x6C));
      *arg1 = temp_value;
      arg1 += 1;
      do
      {
      }
      while (0);
    }
    else
    {
      temp_v0 = ((u8 *) arg0) + (var_a2 * 4);
      var_a2 += 1;
      temp_value = *((u8 *) (temp_v0 + 0x6C));
      *arg1 = *((u8 *) (temp_v0 + 0x6C));
      arg1 += 1;
    }
  }
  while (var_a2 < 2);
  return (s32) (arg1 - var_a3);
}
