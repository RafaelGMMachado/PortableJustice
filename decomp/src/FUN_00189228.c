#include "../include/common.h"
s32 FUN_00189228(void *arg0)
{
  s64 new_var2;
  u8 value;
  new_var2 = *((u16 *) (((u8 *) arg0) + 0x46));
  value = new_var2;
  return value & 3;
}
