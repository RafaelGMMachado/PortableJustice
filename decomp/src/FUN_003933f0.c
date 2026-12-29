#include "../include/function_names.h"
extern char D_006EBC70[];
extern char D_003E04B0[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillBCPowerKick_type(void)
{
    if (*(int *)D_006EBC70 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBC70, D_003E04B0, &D_003FC1B0);
    }
    return D_006EBC70;
}
