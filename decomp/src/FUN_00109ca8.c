#include "../include/function_names.h"
#include "../include/common.h"
extern char D_003C9A08[];
extern s32 D_003F6DF8;
asm(".extern D_003F6DF8, 4");
extern s32 D_003F6DFC;
asm(".extern D_003F6DFC, 4");
void FUN_0015f4a8(s32);
void FUN_0015f4d0(s32);
void debug_print(s32, char *, s32);
s32 lib_strcasecmp(void *, s32);
void FUN_00109ca8(char *o, s32 a, s32 b)
{
  s32 i;
  if (a == 1)
  {
    *(s32 *)(o + 0x38) = 0;
    *(s32 *)(o + 0x3C) = 0;
    *(s32 *)(o + 0x88) = 0;
    D_003F6DFC = 0;
    if (D_003F6DF8 != 0)
    {
      D_003F6DF8 = 0;
      FUN_0015f4d0(-1);
    }
  }
  else if ((u32)(a - 8) < 3)
  {
    D_003F6DF8 = 1;
    FUN_0015f4a8(0);
  }
  else if ((u32)(a - 2) < 2)
  {
    for (i = 0; i < *(s8 *)(o + 0xD48); i++)
    {
      if (lib_strcasecmp(o + i * 0x28 + 0x1A6, b) == 0)
        break;
    }
    *(s8 *)(o + 0xD49) = i;
  }
  else if (a == 7)
  {
    D_003F6DFC = 1;
  }
  debug_print(2, D_003C9A08, a);
  *(s32 *)(o + 0x34) = a;
}
