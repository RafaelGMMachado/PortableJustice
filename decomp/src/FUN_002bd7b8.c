#include "../include/common.h"
struct VEnt { short delta; short index; void *(*fn)(void *); };

struct Obj__FUN_002bd7b8
{
  char *vt;
  char pad4[0x20c];
  s32 f210;
  char pad214[0xc0];
  char f2d4;
  char pad2d5[3];
  s32 f2d8;
};
extern char D_003C3238[];
void FUN_003941d8(struct Obj__FUN_002bd7b8 *);
void FUN_002b99f8(void *);
void FUN_002bb2f8(void *, void *);
void FUN_002b63a0(void *, void *);
void FUN_002ba018(void *, void *);
void FUN_002bd078(void *);
struct Obj__FUN_002bd7b8 *FUN_002bd7b8(struct Obj__FUN_002bd7b8 *o, char *s)
{
  char *p = (char *)o + 4;
  FUN_003941d8(o);
  o->vt = D_003C3238;
  FUN_002b99f8(p);
  FUN_002bb2f8((char *)o + 0x120, p);
  FUN_002b63a0((char *)o + 0x158, s);
  FUN_002ba018((char *)o + 0x1f0, ((struct VEnt *)*(char **)s + 1)->fn(s + ((struct VEnt *)*(char **)s + 1)->delta));
  o->f210 = 0;
  FUN_002bd078((char *)o + 0x214);
  FUN_002bd078((char *)o + 0x274);
  o->f2d4 = 1;
  o->f2d8 = 0;
  return o;
}
