#include "../include/function_names.h"
#include "../include/common.h"
struct VEnt { short delta; short index; void (*fn)(void *, s32); };
struct Slot__FUN_001cccc8
{
  char pad[0x70];
  void *f70;
  char pad74[0x44];
};
extern struct Slot__FUN_001cccc8 D_006C2D60[];
extern void FUN_001ccd58(s32);
extern s32 FUN_001ccca8(s32);
extern char *player_bot_get(s32);

void FUN_001cccc8(s32 a)
{
  s32 i;
  char *o;
  i = 0;
  FUN_001ccd58(a);
  for (i = 0; i < 2; i++)
    if (FUN_001ccca8(i))
      return;
  o = player_bot_get(a);
  (*(struct VEnt **)o)[1].fn(o + (*(struct VEnt **)o)[1].delta, a);
  D_006C2D60[a].f70 = o;
}
