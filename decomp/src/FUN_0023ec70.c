#include "../include/function_names.h"
#include "../include/common.h"

struct M__FUN_0023ec70
{
  f32 m[12];
};
struct Obj__FUN_0023ec70
{
  char pad[0x10];
  s32 f10;
};
void lib_memset(void *, s32, s32);
void FUN_00140fb0(void *);
void FUN_00142168(void *, f32, f32, f32);
void FUN_00141bf0(void *, s32, s32);
void FUN_00189318(void *, s32, s32);
void FUN_00141618(void *, void *, void *);
struct M__FUN_0023ec70 FUN_0023ec70(struct Obj__FUN_0023ec70 *o)
{
  struct M__FUN_0023ec70 a;
  struct M__FUN_0023ec70 b;
  lib_memset(&a, 0, 0x30);
  FUN_00140fb0(&a);
  FUN_00142168(&a, -1.436f, 6.0f, 0.0f);
  FUN_00141bf0(&a, 2, -0x79cd);
  FUN_00189318(&b, o->f10, 1);
  FUN_00141618(&b, &a, &b);
  return b;
}
