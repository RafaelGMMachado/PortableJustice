#include "../include/function_names.h"
extern char D_003BF1A8[];
extern void ProjectileEffect_construct(void *, int, int);
char *WhiteMartianPistolParticleEffect_construct(char *o, int a1, int a2)
{
  int new_var;
 do { } while (0);
  new_var = a1;
  ProjectileEffect_construct(o, new_var, a2);
  *((int *) (o + 0x14)) = a2;
  *((char **) (o + 0x10)) = D_003BF1A8;
  return o;
}
