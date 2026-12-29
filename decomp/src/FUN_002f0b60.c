#include "../include/function_names.h"
#include "../include/common.h"
struct VEnt { short delta; short index; void *(*fn)(void *); };

struct Obj__FUN_002f0b60
{
  struct VEnt *vt;
  char pad4[0x488];
  s32 f48c;
  s32 f490;
  char pad494[4];
  char f498[0x68];
  s32 f500;
};
void FUN_002cb4d0(struct Obj__FUN_002f0b60 *);
void FUN_002cb640(struct Obj__FUN_002f0b60 *, void *, f32);
s64 actor_get_flags(struct Obj__FUN_002f0b60 *);
s32 FUN_00188fd0(struct Obj__FUN_002f0b60 *, volatile u64);
void FUN_002f0b60(struct Obj__FUN_002f0b60 *o, s32 a)
{
  FUN_002cb4d0(o);
  o->f490 = 0;
  o->f48c = 9;
  if (a)
    FUN_002cb640(o, o->vt[1].fn((char *)o + o->vt[1].delta), 100.0f);
  else
    FUN_002cb640(o, o->f498, 100.0f);
  FUN_00188fd0(o, actor_get_flags(o) | ((u64)0x8000 << 24));
  o->f500 = 1;
}
