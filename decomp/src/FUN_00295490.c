#include "../include/function_names.h"
#include "../include/common.h"

struct V3__FUN_00295490
{
  f32 x;
  f32 y;
  f32 z;
};
struct Obj__FUN_00295490
{
  char *vt;
  char pad4[0x54];
  s32 f58;
  s32 f5c;
  s32 f60;
};
extern char D_003E4950[];
extern char D_003BEAF8[];
void GameObject_construct_00188550(struct Obj__FUN_00295490 *, char *, struct V3__FUN_00295490 *, s32);
s64 actor_get_flags(struct Obj__FUN_00295490 *);
s32 FUN_00188fd0(struct Obj__FUN_00295490 *, volatile u64);
void FUN_00181ce8(struct Obj__FUN_00295490 *);
struct Obj__FUN_00295490 *dirty_ParticleEffect_construct(struct Obj__FUN_00295490 *o, struct V3__FUN_00295490 *v, s32 n)
{
  struct V3__FUN_00295490 t = *v;
  GameObject_construct_00188550(o, D_003E4950, &t, 0);
  o->vt = D_003BEAF8;
  o->f58 = n;
  o->f5c = 0;
  o->f60 = 0;
  FUN_00188fd0(o, actor_get_flags(o) | 0x200200);
  FUN_00181ce8(o);
  return o;
}
