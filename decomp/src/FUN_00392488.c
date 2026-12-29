#include "../include/function_names.h"
extern char D_006EBAB0[];
extern char D_003DF470[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillShockBowShot_type(void)
{
    if (*(int *)D_006EBAB0 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBAB0, D_003DF470, &D_003FC1B0);
    }
    return D_006EBAB0;
}
