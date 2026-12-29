#include "../include/function_names.h"
#include "../include/common.h"

struct E__FUN_002b99f8
{
  s32 a;
  s32 b;
  char pad8[0x14];
  s16 h;
  char pad1e[2];
};
extern char D_003C35B0[];
void IAnimation_construct_00394d90(char *);
void FUN_00106570(char *);
char *StandardAnimation_construct(char *o)
{
  struct E__FUN_002b99f8 *p;
  char *q;
  s32 i;
  IAnimation_construct_00394d90(o);
  *(s32 *)(o + 4) = 0;
  q = o + 4;
  *(char **)o = D_003C35B0;
  p = (struct E__FUN_002b99f8 *)(o + 0xc);
  i = 0;
  do
  {
    p->a = 0;
    i--;
    p->b = 0;
    p->h = 0;
    p++;
  } while (i != -1);
  p = (struct E__FUN_002b99f8 *)(q + 0x28);
  q[5] = 1;
  i = 6;
  do
  {
    p->a = 0;
    i--;
    p->b = 0;
    p->h = 0;
    p++;
  } while (i != -1);
  q[5] = 8;
  *(s32 *)(o + 0x10c) = 0;
  *(s32 *)(o + 0x110) = 0;
  *(s16 *)(o + 0x114) = 0;
  *(s32 *)(o + 0x118) = 0;
  FUN_00106570(q);
  return o;
}
