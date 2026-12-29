
#include "../include/function_names.h"
struct T
{
  int a;
  int b;
  int c;
};
struct O
{
  char *vt;
  int f4;
  struct T t;
  int f14;
  char f18;
  char pad;
  short f1a;
  short f1c;
  char pad2[2];
  int f20;
  short f24;
};
extern char D_003C3448[];
extern void ITarget_construct(struct O *);
extern void handle_set(int *, int);
struct O *StandardTarget_construct(struct O *o)
{
  struct O *new_var2;
  struct T *t;
  struct O **new_var;
  ITarget_construct(o);
  o->f4 = 0;
  o->vt = D_003C3448;
  handle_set(&o->f4, 0);
  t = &o->t;
  o->t.a = 0;
  new_var2 = o;
  t->b = 0;
  new_var = &o;
  t->c = 0;
  o->f14 = 0;
  (*new_var)->f18 = 0;
  o->f1c = (o->f1a = 2);
  new_var2->f24 = -1;
  o->f20 = 0;
  return o;
}
