/* g++ 2.95 constructor shape (hypothesis); the base constructor receives the
   second argument too. */
#include "../include/function_names.h"
extern char D_003B2600[];
extern void Effect_construct(char *, int);
extern int FUN_00294700(void);
extern int FUN_002947c8(int, int, int);

char *EffectSonicAttack_construct(char *self, int a1)
{
    Effect_construct(self, a1);
    *(char **)(self + 8) = D_003B2600;
    *(int *)(self + 0xC) = 0;
    *(int *)(self + 0x10) = FUN_002947c8(FUN_00294700(), a1, 0x15);
    return self;
}
