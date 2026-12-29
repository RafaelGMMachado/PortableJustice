#include "../include/function_names.h"
extern char D_006EBB30[];
extern char D_003DF8E0[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillWhirlpool_type(void)
{
    if (*(int *)D_006EBB30 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBB30, D_003DF8E0, &D_003FC1B0);
    }
    return D_006EBB30;
}
