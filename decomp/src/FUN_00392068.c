#include "../include/function_names.h"
extern char D_006EBA30[];
extern char D_003DEBF0[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillBowShot_type(void)
{
    if (*(int *)D_006EBA30 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBA30, D_003DEBF0, &D_003FC1B0);
    }
    return D_006EBA30;
}
