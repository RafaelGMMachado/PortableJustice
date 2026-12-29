#include "../include/function_names.h"
#include "../include/common.h"

void lib_memset(void *, s32, s32);
void FUN_00142f98(void *, s32);
void FUN_001424a8(void *, void *, void *);
void FUN_001f48e0(void *a0, void *a1, void *a2, f32 ang)
{
  char m[0x24];
  f32 h;
  s16 t;
  h = ang * 0.5f;
  t = (s32)(h * 182.04445f);
  lib_memset(m, 0, 0x24);
  FUN_00142f98(m, t);
  FUN_001424a8(a1, m, a0);
  FUN_00142f98(m, (s16)(s32)((360.0f - h) * 182.04445f));
  FUN_001424a8(a2, m, a0);
}
