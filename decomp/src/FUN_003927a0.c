#include "../include/function_names.h"
extern char D_006EBB10[];
extern char D_003DF7D0[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillWaterbolt_type(void)
{
    if (*(int *)D_006EBB10 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBB10, D_003DF7D0, &D_003FC1B0);
    }
    return D_006EBB10;
}
