#include "../include/function_names.h"
asm(".extern D_003F7230, 4");

#include "../include/common.h"
struct Q__FUN_0025a298
{
  char p[12];
  int fC;
};
void Effect_destroy(char *a0, int a1);
void list_free_all(int **a0);
void FUN_0017b3b0(void *a0);
int handle_target(struct Q__FUN_0025a298 **a0);
s32 lump_get_entry(s32 *, s32, s32);
s32 FUN_001a4038(s32);
s32 FUN_001a43f8(s32, s32, f32);
extern volatile long long D_003B2D30;
extern char D_003CB008[];
extern s32 D_003F7230;
void EffectWhirlpool_destroy(s8 *arg0, s32 arg1)
{
  s8 *new_var;
  s32 new_var2;
  s32 temp_s0;
  new_var2 = *((s32 *) (((char *) arg0) + 0x334));
  *((volatile long long **) (((char *) arg0) + 0x8)) = &D_003B2D30;
  FUN_001a4038(new_var2);
  new_var = arg0;
  temp_s0 = lump_get_entry((s32 *)D_003CB008, D_003F7230, 1);
  FUN_001a43f8(temp_s0, (s32) handle_target((struct Q__FUN_0025a298 **) (new_var + 4)), 1.0f);
  list_free_all((int **) (new_var + 0x324));
  Effect_destroy((char *) new_var, 0);
  if (arg1 & 1)
  {
    FUN_0017b3b0(new_var);
  }
}
