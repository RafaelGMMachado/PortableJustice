#include "../include/function_names.h"
asm(".extern D_003FC0C8, 8");
extern char D_006E9ED0[];
extern char D_003CB380[];
extern char D_003FC0C8[8];
extern void Effect_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *EffectExplodeOnDeath_type(void)
{
    if (*(int *)D_006E9ED0 == 0) {
        Effect_type();
        __si_type_info_construct(D_006E9ED0, D_003CB380, D_003FC0C8);
    }
    return D_006E9ED0;
}
