#include "../include/common.h"
struct P { s32 a, b; };
extern s32 D_003FC060;
asm(".extern D_003FC060, 4");
extern struct P D_003FC068;
asm(".extern D_003FC068, 8");
s32 FUN_0017c720(void *);
void FUN_0017c738(void *, s32);
struct P *FUN_0033d1d8(struct P *);

void FUN_0033d1f8(s32 arg0, s32 arg1)
{
  if (arg1 == 0xFFFF)
  {
    if (arg0 != 0)
    {
      FUN_0017c720(&D_003FC060);
      FUN_0033d1d8(&D_003FC068);
    }
    else
    {
      FUN_0017c738(&D_003FC060, 2);
    }
  }
}
