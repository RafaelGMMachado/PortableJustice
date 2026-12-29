#include "../include/function_names.h"
extern char D_006EBB90[];
extern char D_003DFBF8[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillThanaStrike_type(void)
{
    if (*(int *)D_006EBB90 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBB90, D_003DFBF8, &D_003FC1B0);
    }
    return D_006EBB90;
}
