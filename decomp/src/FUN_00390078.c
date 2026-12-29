#include "../include/function_names.h"
extern char D_006EB6A0[];
extern char D_003DC7E8[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillPowerKick_type(void)
{
    if (*(int *)D_006EB6A0 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EB6A0, D_003DC7E8, &D_003FC1B0);
    }
    return D_006EB6A0;
}
