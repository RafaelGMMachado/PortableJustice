#include "../include/function_names.h"
typedef struct H { int a; int b; int c; int d; } H;
typedef struct O { char p0[0x2C]; char def[0x14]; H h; } O;
static inline int empty(H *h)
{
  int r = 0;
  if (h->b == 0x7FFFFFFF)
  {
    r = h->d == 0;
  }
  return r;
}
void *StandardBehaviorThread_v5(O *o)
{
  if (empty(&o->h))
  {
    return o->def;
  }
  return &o->h;
}
