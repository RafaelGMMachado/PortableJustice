#include "../include/function_names.h"
#include "../include/common.h"
struct VEnt { short delta; short index; void *(*fn)(void *); };
#define VC(o, n) ((struct VEnt *)*(void **)(o))[n].fn((char *)(o) + ((struct VEnt *)*(void **)(o))[n].delta)
struct Slot__FUN_001c7a98
{
  char pad[0x6c];
  void *f6c;
  char pad70[0x48];
};
extern struct Slot__FUN_001c7a98 D_006C2D60[];
extern s32 FUN_001ca4f0(void *);
extern void *handle_target(void *);
extern u64 actor_get_flags(void *);

s32 FUN_001c7a98(s32 idx, s32 mode)
{
  void *o = D_006C2D60[idx].f6c;
  if (o && FUN_001ca4f0(o) == 1 && mode == 8)
  {
    void *a = VC(o, 37);
    void *b = VC(a, 3);
    if (actor_get_flags(handle_target(b)) & ((u64)0x8000 << 19))
      return 0;
  }
  if (mode == 0 || mode == 8)
    return 1;
  return 0;
}
