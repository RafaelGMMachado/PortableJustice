#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

struct V3__FUN_0029e2f0
{
  f32 x;
  f32 y;
  f32 z;
};
struct Obj__FUN_0029e2f0
{
  char *vt;
  char pad4[0x228];
  s32 f22c;
  char pad230[4];
  f32 f234;
  s32 f238;
  s32 f23c;
  s32 f240;
  char f244;
  u8 f245;
};
extern char D_003BFA88[];
void Prop_construct_0029c218(struct Obj__FUN_0029e2f0 *, struct V3__FUN_0029e2f0 *, s32, s32, TargetMask, s32);
void FUN_00397e50(void *);
s64 actor_get_flags(struct Obj__FUN_0029e2f0 *);
s32 FUN_00188fd0(struct Obj__FUN_0029e2f0 *, volatile u64);
void FUN_0029e7b0(struct Obj__FUN_0029e2f0 *, s32);
struct Obj__FUN_0029e2f0 *PhProp_construct_0029e2f0(struct Obj__FUN_0029e2f0 *o, struct V3__FUN_0029e2f0 *v, f32 ang, s32 u3, s32 u4, TargetMask u5, s32 last)
{
  struct V3__FUN_0029e2f0 t = *v;
  Prop_construct_0029c218(o, &t, u3, u4, u5, last);
  o->vt = D_003BFA88;
  FUN_00397e50((char *)o + 0x190);
  o->f234 = ang;
  o->f238 = 0;
  o->f23c = 0;
  o->f240 = 0;
  o->f244 = 0;
  o->f245 = 0xf0;
  FUN_00188fd0(o, actor_get_flags(o) | ((u64)0x8010 << 22));
  o->f22c = 0;
  FUN_0029e7b0(o, last);
  return o;
}
