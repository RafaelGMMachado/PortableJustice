#include "../include/function_names.h"
extern char D_006EB740[];
extern char D_003DCED8[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillPhaseCharge_type(void)
{
    if (*(int *)D_006EB740 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EB740, D_003DCED8, &D_003FC1B0);
    }
    return D_006EB740;
}
