#include "../include/function_names.h"
#include "../include/common.h"

struct Obj__FUN_00188fc8
{
  char pad[80];
  s64 f50;
};
s64 actor_get_flags(struct Obj__FUN_00188fc8 *a0);
s32 FUN_00188fd0(struct Obj__FUN_00188fc8 *, volatile u64);
void FUN_002cc230(struct Obj__FUN_00188fc8 *arg0, s32 arg1)
{
  if (arg1 != 0)
  {
    FUN_00188fd0(arg0, actor_get_flags(arg0) | ((s64)0x8000 << 24));
    return;
  }
  FUN_00188fd0(arg0, actor_get_flags(arg0) & ((((s64)(s32)0xBFFFFFFF) << 9) | 0x1FF));
}
