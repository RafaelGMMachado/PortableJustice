#include "../include/function_names.h"
struct VEntry
{
  short delta;
  short index;
  void *(*fn)(void *, ...);
};
struct Obj
{
  struct VEntry *vt;
};
struct Self
{
  char pad[4];
  int ref;
  char pad2[0x24];
  int value;
};
extern struct Obj *handle_target(void *);
void EffectCharmed_v1(struct Self *self)
{
  struct VEntry *new_var;
  struct Obj *o = handle_target(&self->ref);
  new_var = o->vt;
  {
    struct Obj *p = o->vt[39].fn(((char *) o) + new_var[39].delta);
    new_var = p->vt;
    p->vt[13].fn(((char *) p) + new_var[13].delta, self->value);
  }
}
