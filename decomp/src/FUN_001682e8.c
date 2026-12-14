#include "../include/common.h"

asm(".extern D_003F7968, 8");
asm(".extern D_003F7970, 8");


extern char D_003F7968[8];
extern char D_003F7970[8];
void FUN_001682e8(s32 arg0)
{
  u64 new_var;
  D_003F7970[arg0] = 2;
  new_var = 0x80;
  D_003F7968[arg0] = new_var;
}
