#include "../include/common.h"
extern s32 D_006EB390[];
extern s32 D_003D9BE8[];
extern s32 D_003FC0C8;
s32 *FUN_00381d38(void);
s32 FUN_00345c10(void *, void *, void *);

s32 *FUN_0038e3f0(void)
{
  s32 *self = D_006EB390;
  if (self[0] == 0)
  {
    FUN_00381d38();
    FUN_00345c10(self, D_003D9BE8, &D_003FC0C8);
  }
  return self;
}
