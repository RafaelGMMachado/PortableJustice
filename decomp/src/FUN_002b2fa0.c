#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
s32 FUN_001a4038(s32);
void CaveFireTrap_v34(void *arg0, s32 arg1)
{
  if (arg1 != 0)
  {
    *((s32 *) (((char *) arg0) + 0x98)) = 1;
    return;
  }
  FUN_001a4038(*((s32 *) (((char *) arg0) + 0x9C)));
  *((s32 *) (((char *) arg0) + 0x98)) = 0;
  *((s32 *) (((char *) arg0) + 0xA0)) = 0;
  *((s32 *) (((char *) arg0) + 0x9C)) = -1;
}
