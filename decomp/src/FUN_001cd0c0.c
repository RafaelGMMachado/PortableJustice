#include "../include/common.h"
typedef struct 
{
  s32 a;
  s32 b;
} S;
typedef struct 
{
  char pad[0x8C];
  S s[5];
} O;
s32 FUN_001cd0c0(O *o)
{
  s32 n = 0;
  s32 i;
  s64 new_var;
  for (i = 0; i < 5; i++)
  {
    new_var = 0;
    n = (o->s[i].a > new_var) + n;
  }

  return n;
}
