#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern s32 FUN_00147c78(s32);
extern s32 task_remove(void (*)());
extern s32 FUN_00169c70(s32);
extern s32 lib_strcpy(s8 *, s8 *);
extern s8 D_003F78BF;
extern s8 D_003FAC68;
extern s8 D_00575A18[];

void task_deathTask(void)
{
  s8 st;
  st = D_003FAC68;
  switch (st)
  {
  case 0:
    if (FUN_00169c70(4) == 0x80)
      D_003FAC68 = (u8) D_003FAC68 + 1;
    break;
  case 1:
    lib_strcpy(D_00575A18, D_00575A18 + 9);
    FUN_00147c78(8);
    D_003F78BF = st;
    D_003FAC68 = (u8) D_003FAC68 + 1;
    break;
  case 2:
    if (D_00575A18[0] == 0)
    {
      D_003F78BF = 0;
      task_remove(task_deathTask);
    }
    break;
  }
}
