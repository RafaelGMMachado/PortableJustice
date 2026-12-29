#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
struct Obj__FUN_002bf3d8
{
  void *vt;
};
extern char D_003C63C0[];
void FUN_0017b3b0(char *arg0);
void GameObject_destroy(char *a0, int a1);
void StandardModel_destroy(struct Obj__FUN_002bf3d8 *a0, int a1);
s32 StandardEffects_destroy(void *a0, s32 a1);
void boss_WMLeaderFusionGeneratorTrigger_destroy(char *arg0, s32 arg1)
{
  *((void **) arg0) = D_003C63C0;
  StandardEffects_destroy(arg0 + 0x88, 2);
  do
  {
  }
  while (0);
  StandardModel_destroy((struct Obj__FUN_002bf3d8 *) (arg0 + 0x58), 2);
  GameObject_destroy(arg0, 0);
  if (arg1 & 1)
  {
    FUN_0017b3b0(arg0);
  }
}
