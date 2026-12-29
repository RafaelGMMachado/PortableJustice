#include "../include/function_names.h"
extern char D_006EC940[];
extern char D_003EA870[];
extern char D_003FC0C8;
void Effect_type(void);
void __si_type_info_construct(void *, char *, void *);

void *boss_EffectPersistantLightningBolt_type(void)
{
    if (*(int *)D_006EC940 == 0) {
        Effect_type();
        __si_type_info_construct(D_006EC940, D_003EA870, &D_003FC0C8);
    }
    return D_006EC940;
}
