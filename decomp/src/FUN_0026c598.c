#include "../include/function_names.h"
struct O
{
  char *vt;
  char pad[0x5C];
  char a60[0x30];
  char a90[0x14];
  char aa4[0x18];
  char abc[4];
};
extern int FUN_0017b3b0(struct O *);
extern int GameObject_destroy(struct O *, int);
extern int StandardExternalForce_destroy(char *, int);
extern int StandardSlave_destroy(char *, int);
extern int StandardModel_destroy(char *, int);
extern int StandardEffects_destroy(char *, int);
extern char D_003BCDD0[];
void Breakable_destroy(struct O *o, int flags)
{
  struct O *new_var;
  int new_var2;
  o->vt = D_003BCDD0;
  StandardEffects_destroy(o->abc, 2);
 do { new_var2 = 2; StandardExternalForce_destroy(o->aa4, new_var2); } while (0);
  if (1)
  {
    StandardSlave_destroy(o->a90, new_var2);
  }
  new_var = o;
  StandardModel_destroy(new_var->a60, new_var2);
  GameObject_destroy(o, 0);
  if (flags & 1)
  {
    FUN_0017b3b0(o);
  }
}
