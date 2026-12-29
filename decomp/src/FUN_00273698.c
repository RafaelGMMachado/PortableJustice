#include "../include/function_names.h"
typedef int s64 __attribute__((mode(DI)));
struct VEnt { short delta; short index; int (*fn)(void *, int); };

struct Tgt__FUN_00273698
{
  char pad[0x72c];
  void *tab[0x14];
  int f77c;
  char pad780[4];
  int f784;
  char pad788[4];
  int f78c;
};
struct Slot__FUN_00273698
{
  char pad[0x6c];
  struct Tgt__FUN_00273698 *f6c;
  char pad70[0x48];
};
struct Obj__FUN_00273698
{
  char pad0[0x58];
  s64 f58;
  char pad60[0x2c];
  int f8c;
  char pad90[0x28];
  int fb8;
};
extern struct Slot__FUN_00273698 D_006C2D60[];
extern void *handle_target(void *);
extern void FUN_00181ce8(void *);

static inline int handle_ok(int *h)
{
  return *h != 0;
}

static inline int obj_side(struct Obj__FUN_00273698 *o)
{
  return (int)(o->f58 >> 1) & 1;
}

void FUN_00273698(struct Obj__FUN_00273698 *o, int flag)
{
  struct Tgt__FUN_00273698 *p;
  void *t;
  struct VEnt *v;
  s64 f = o->f58;
  o->f58 = f & ~1;
  o->f8c += 15;
  if ((f & 0x400) && handle_ok(&o->fb8))
    FUN_00181ce8(handle_target(&o->fb8));
  if (flag)
  {
    p = D_006C2D60[obj_side(o)].f6c;
    t = p->tab[p->f784];
    v = (struct VEnt *)*(void **)((char *)t + 0xc) + 5;
    if (v->fn((char *)t + v->delta, 0))
      p->f78c = 0;
  }
}
