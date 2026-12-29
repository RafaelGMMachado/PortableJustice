#include "../include/function_names.h"
#include "../include/common.h"
struct VEntP { short delta; short index; struct V3__FUN_00242890 *(*fn)(void *); };
struct VEntF { short delta; short index; f32 (*fn)(void *); };

struct V3__FUN_00242890
{
  f32 x;
  f32 y;
  f32 z;
};
struct Obj__FUN_00242890
{
  char pad[0xc4];
  s32 fc4;
};
extern void *handle_target(void *);

struct V3__FUN_00242890 *FUN_00242890(struct V3__FUN_00242890 *r, struct Obj__FUN_00242890 *o)
{
  struct V3__FUN_00242890 t;
  void *p;
  void *p2;
  s32 *q = &o->fc4;
  struct VEntP *vp;
  struct VEntF *vf;
  if (o->fc4 == 0)
  {
    r->x = 0;
    r->y = 0;
    r->z = 0;
  }
  else
  {
    p = handle_target(q);
    vp = (struct VEntP *)*(void **)p + 1;
    t = *vp->fn((char *)p + vp->delta);
    p2 = handle_target(q);
    vf = (struct VEntF *)*(void **)p2 + 7;
    t.z += vf->fn((char *)p2 + vf->delta) * 0.65f;
    *r = t;
  }
  return r;
}
