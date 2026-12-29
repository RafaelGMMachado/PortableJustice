#include "../include/function_names.h"
struct B
{
  int a;
  char p[0x14];
  int f18;
};
struct O
{
  char p[0x7C];
  struct B *b;
};
extern void FUN_003297d0(char *, int);
void FShape_v15(struct O *o, int a, int b)
{
  struct B *p = o->b;
  int new_var;
  new_var = 0x40;
  if (p)
  {
    p->a = new_var;
    o->b->f18 = a;
    FUN_003297d0(((char *) o->b) + 0x1C, b);
  }
}
