#include "../include/function_names.h"
#include "../include/common.h"

struct Obj__FUN_002a8560
{
  char pad[0x88];
  s32 f88;
  s32 f8c;
};
s64 actor_get_flags(struct Obj__FUN_002a8560 *);
s32 FUN_00188fd0(struct Obj__FUN_002a8560 *, volatile u64);
void FUN_002a8560(struct Obj__FUN_002a8560 *o, s32 a)
{
  s32 v = o->f88;
  if (a == v)
    return;
  if (a == 0 && v == 1)
    return;
  o->f88 = a;
  if (a == 0)
    FUN_00188fd0(o, actor_get_flags(o) & ~0x200);
  if (o->f88 == 2)
    FUN_00188fd0(o, actor_get_flags(o) | 0x200);
  o->f8c = 0;
}
