
#include "../include/function_names.h"
struct V
{
  int a;
  int b;
  int c;
} __attribute__((packed, aligned(4)));
struct O
{
  char pad[4];
  int f4;
  struct V v;
  int f14;
  char f18;
  char pad2;
  short f1a;
  short f1c;
  char pad3[2];
  int f20;
  short f24;
};
extern void handle_set(int *, int);
void StandardTarget_v1(struct O *o)
{
  struct O *new_var;
  struct V z;
  handle_set(&o->f4, 0);
  z.a = 0;
  z.b = 0;
  z.c = 0;
  (new_var = o)->v = z;
  o->f24 = -1;
  o->f18 = 0;
  o->f1a = 2;
  (*o).f20 = 0;
  o->f1c = 2;
  o->f14 = 0;
}
