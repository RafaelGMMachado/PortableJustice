#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern char D_003B8028[];
extern char D_003B80C0[];
extern void list_free_all(void *);
extern void FUN_0017c7e8(char *);
extern void StandardTarget_destroy(void *, s32);
extern void PlayerBotStateAttack_v6(void *, s32);
extern void PlayerBotStateKnockBack_v6(void *, s32);

void StandardPlayerBot_destroy(char *self, s32 flags)
{
  *(char **)self = D_003B8028;
  list_free_all(self + 0x1EC);
  list_free_all(self + 0x14C);
  list_free_all(self + 0x148);
  list_free_all(self + 0xD0);
  list_free_all(self + 0xCC);
  list_free_all(self + 0xC8);
  list_free_all(self + 0xC4);
  list_free_all(self + 0xC0);
  list_free_all(self + 0xBC);
  list_free_all(self + 0xB8);
  StandardTarget_destroy(self + 0x6C, 2);
  PlayerBotStateKnockBack_v6(self + 0x4C, 2);
  PlayerBotStateAttack_v6(self + 0x24, 2);
  *(char **)(self + 0x10) = D_003B80C0;
  if (flags & 1)
    FUN_0017c7e8(self);
}
