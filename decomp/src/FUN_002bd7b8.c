#include "../include/function_names.h"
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
void IBehavior_construct_003941d8(struct Obj__FUN_002bd7b8 *);
void StandardAnimation_construct(void *);
void StandardAction_construct(void *, void *);
void StandardSteering_construct_002b63a0(void *, void *);
void StandardActivityMetrics_construct(void *, void *);
void StandardBehaviorThread_construct(void *);
struct Obj__FUN_002bd7b8 *StandardBehavior_construct(struct Obj__FUN_002bd7b8 *o, char *s)
{
  char *p = (char *)o + 4;
  IBehavior_construct_003941d8(o);
  o->vt = D_003C3238;
  StandardAnimation_construct(p);
  StandardAction_construct((char *)o + 0x120, p);
  StandardSteering_construct_002b63a0((char *)o + 0x158, s);
  StandardActivityMetrics_construct((char *)o + 0x1f0, ((struct VEnt *)*(char **)s + 1)->fn(s + ((struct VEnt *)*(char **)s + 1)->delta));
  o->f210 = 0;
  StandardBehaviorThread_construct((char *)o + 0x214);
  StandardBehaviorThread_construct((char *)o + 0x274);
  o->f2d4 = 1;
  o->f2d8 = 0;
  return o;
}
