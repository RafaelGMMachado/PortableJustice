#include "../include/function_names.h"
#include "../include/common.h"
extern char D_003B3308[];
extern void Effect_construct(char *, char *);
extern s64 actor_get_flags(char *);
extern s32 FUN_00188fd0(char *, volatile u64);
char *EffectFadeActor_construct(char *self, char *obj)
{
  char *new_var;
 do { if (1) { Effect_construct(self, obj); *((char **) (self + 8)) = D_003B3308; new_var = self + 0xC; *((int *) new_var) = 0; } FUN_00188fd0(obj, actor_get_flags(obj) | 0x200); *((int *) (self + 0xC)) = 0; return self; } while (0);
}
