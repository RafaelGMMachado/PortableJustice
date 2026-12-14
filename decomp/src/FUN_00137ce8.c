asm(".extern D_003F7230, 4");

#include "../include/common.h"
struct Q__FUN_0025a298
{
  char p[12];
  int fC;
};
void FUN_0011b3b8(char *a0, int a1);
void FUN_00174b78(int **a0);
void FUN_0017b3b0(void *a0);
int FUN_0025a298(struct Q__FUN_0025a298 **a0);
s32 FUN_00176f38(s32 *, s32, s32);
s32 FUN_001a4038(s32);
s32 FUN_001a43f8(s32, s32, f32);
extern volatile long long D_003B2D30;
extern char D_003CB008[];
extern s32 D_003F7230;
void FUN_00137ce8(s8 *arg0, s32 arg1)
{
  s8 *new_var;
  s32 new_var2;
  s32 temp_s0;
  new_var2 = *((s32 *) (((char *) arg0) + 0x334));
  *((volatile long long **) (((char *) arg0) + 0x8)) = &D_003B2D30;
  FUN_001a4038(new_var2);
  new_var = arg0;
  temp_s0 = FUN_00176f38((s32 *)D_003CB008, D_003F7230, 1);
  FUN_001a43f8(temp_s0, (s32) FUN_0025a298((struct Q__FUN_0025a298 **) (new_var + 4)), 1.0f);
  FUN_00174b78((int **) (new_var + 0x324));
  FUN_0011b3b8((char *) new_var, 0);
  if (arg1 & 1)
  {
    FUN_0017b3b0(new_var);
  }
}
