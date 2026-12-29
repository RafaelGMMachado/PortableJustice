#include "../include/function_names.h"
struct VEnt
{
  short delta;
  short index;
  int (*fn)(void *, int);
};
struct Node__FUN_002bfe00
{
  char pad[0xc];
  char *f0c;
};
struct Iter__FUN_002bfe00
{
  int f0;
  struct Node__FUN_002bfe00 *cur;
  char pad[0x18];
};
#ifdef __mips__
void FUN_00174ce0(struct Iter__FUN_002bfe00 *, void *, int);
#else
void FUN_00174ce0(struct Iter__FUN_002bfe00 *, void *, long long);
#endif
void FUN_00174dc8(struct Iter__FUN_002bfe00 *);
void FUN_00174d78(struct Iter__FUN_002bfe00 *, int);
int StandardEffects_v8(char *self, int arg)
{
  struct Iter__FUN_002bfe00 it;
  int r = 0;
  char *o;
  struct Node__FUN_002bfe00 *n;
  struct VEnt *v;
  FUN_00174ce0(&it, self + 4, 0);
  n = it.cur;
  while (n)
  {
    o = n->f0c;
    v = ((struct VEnt *) (*((char **) (o + 8)))) + 2;
    if (v->fn(o + v->delta, arg))
    {
      r = 1;
    }
    FUN_00174dc8(&it);
    n = it.cur;
  }

  FUN_00174d78(&it, 2);
  return r;
}
