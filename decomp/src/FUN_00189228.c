#include "../include/function_names.h"
#include "../include/common.h"
s32 GameObject_v9(void *arg0)
{
  s64 new_var2;
  u8 value;
  new_var2 = *((u16 *) (((u8 *) arg0) + 0x46));
  value = new_var2;
  return value & 3;
}
