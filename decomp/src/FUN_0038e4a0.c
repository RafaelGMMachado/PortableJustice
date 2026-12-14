#include "../include/common.h"
extern s32 D_006EB3B0[];
extern s32 D_003D9C18[];
extern s32 D_003FC0C8;
s32 *FUN_00381d38(void);
s32 FUN_00345c10(void *, void *, void *);

s32 *FUN_0038e4a0(void)
{
  s32 *self = D_006EB3B0;
  if (self[0] == 0)
  {
    FUN_00381d38();
    FUN_00345c10(self, D_003D9C18, &D_003FC0C8);
  }
  return self;
}
