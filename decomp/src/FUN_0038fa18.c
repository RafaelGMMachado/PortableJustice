#include "../include/function_names.h"
extern char D_006EB620[];
extern char D_003DC290[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillFlyingCharge_type(void)
{
    if (*(int *)D_006EB620 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EB620, D_003DC290, &D_003FC1B0);
    }
    return D_006EB620;
}
