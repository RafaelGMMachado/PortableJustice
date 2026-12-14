#include "../include/common.h"

struct Obj__FUN_001be3a0
{
  char pad0[0x572];
  s16 a[8];
  f32 b[4];
  s8 c[3];
  char pad597;
  f32 f598;
  f32 f59c;
  f32 f5a0;
  s16 f5a4;
  char pad5a6[2];
  s32 f5a8;
};
void FUN_001bf4e8(struct Obj__FUN_001be3a0 *);
void FUN_001be3a0(struct Obj__FUN_001be3a0 *o)
{
  s32 i;
  i = 0;
  do
  {
    o->a[i] = 0;
    i++;
  } while (i < 8);
  i = 0;
  do
  {
    o->b[i] = -1.0f;
    i++;
  } while (i < 4);
  i = 0;
  do
  {
    o->c[i] = 0;
    i++;
  } while (i < 3);
  o->f598 = -1.0f;
  o->f59c = -1.0f;
  o->f5a0 = -1.0f;
  o->f5a4 = 0;
  if (o->f5a8)
    FUN_001bf4e8(o);
}
