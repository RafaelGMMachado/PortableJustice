#include "../include/function_names.h"
#include "../include/common.h"

struct Obj__FUN_001f61d8
{
  char pad0[8];
  s32 f8;
  s32 fc;
};
extern char D_003DA450[];
extern char D_003DA498[];
void debug_print(s32, void *, s32);
s32 FUN_001f61d8(struct Obj__FUN_001f61d8 *o, s32 a, s32 b)
{
  s32 ok = 1;
  o->f8 = a;
  if (a < 0)
  {
    o->f8 = 0;
    debug_print(0x1000, D_003DA450, a);
    ok = 0;
  }
  o->fc = b;
  if (b >= 0x100)
  {
    o->fc = 0xff;
    debug_print(0x1000, D_003DA498, b);
    ok = 0;
  }
  return ok;
}
