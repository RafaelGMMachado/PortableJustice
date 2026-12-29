#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
extern unsigned long D_003B40C8[];
extern void Effect_construct(char *, char *);
extern void handle_set(char *, char *);
char *EffectAffectDamage_construct(char *self, float x, char *actor)
{
 do { } while (0);
  Effect_construct(self, actor);
  *((int *) (self + 0xC)) = 0;
  *((char **) (self + 8)) = (char *)D_003B40C8;
  handle_set(self + 0xC, actor);
  *((float *) (self + 0x10)) = x;
  return self;
}
