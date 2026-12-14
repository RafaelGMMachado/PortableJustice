#include "../include/common.h"

struct Sub__FUN_002bd078
{
  char pad0[8];
  char *vt;
  s32 fc;
  char pad10[2];
  s16 f12;
};
struct Obj__FUN_002bd078
{
  char *vt;
  char pad4[0x28];
  struct Sub__FUN_002bd078 s2c;
  struct Sub__FUN_002bd078 s40;
  s32 f54;
  s16 f58;
  s16 f5a;
  s16 f5c;
};
extern char D_003C32B8[];
extern char D_003B57D8[];
void FUN_003955b8(struct Obj__FUN_002bd078 *);
void FUN_002ba2c8(void *);
void FUN_0019d000(void *);
struct Obj__FUN_002bd078 *FUN_002bd078(struct Obj__FUN_002bd078 *o)
{
  struct Sub__FUN_002bd078 *a = &o->s2c;
  struct Sub__FUN_002bd078 *b = &o->s40;
  FUN_003955b8(o);
  o->vt = D_003C32B8;
  FUN_002ba2c8((char *)o + 4);
  FUN_0019d000(a);
  a->f12 = 0;
  a->fc = 0;
  a->vt = D_003B57D8;
  FUN_0019d000(b);
  b->vt = D_003B57D8;
  b->fc = 0;
  b->f12 = 0;
  o->f54 = -1;
  o->f58 = 0x22;
  o->f5a = 0;
  o->f5c = 0;
  return o;
}
