#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
struct S
{
  char pad0[0x4F0];
  int a;
};
int boss_KillerFrost_v25(struct S *o, int x)
{
  unsigned long r = o->a;
  r = x ^ r;
  return r == 0;
}
