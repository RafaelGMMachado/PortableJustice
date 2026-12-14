#include "../include/common.h"

struct Ent__FUN_001a5210
{
  char pad0[4];
  char f4;
  char pad5[0x23];
  char f28[0x10];
  u16 f38;
  char pad3a[0x16];
};
extern struct Ent__FUN_001a5210 D_00696A10[];
extern char D_003D37B0[];
void FUN_00380ec0(s32, void *);
void FUN_001a1e68(s32);
void FUN_001a4038(s32);
void FUN_00174b78(void *);
void FUN_001a5210(void)
{
  s32 i;
  FUN_00380ec0(8, D_003D37B0);
  FUN_001a1e68(0);
  FUN_001a1e68(1);
  FUN_001a1e68(2);
  i = 0;
  do
  {
    if ((D_00696A10 + i)->f4)
      FUN_001a4038(i | ((D_00696A10 + i)->f38 << 8) | 0x8000);
    FUN_00174b78((char *)D_00696A10->f28 + i * 0x50);
    i++;
  } while (i < 0x20);
  i = 0;
  do
  {
    FUN_001a4038(i);
    i++;
  } while (i < 0x2b);
}
