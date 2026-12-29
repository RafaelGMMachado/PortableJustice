#include "../include/function_names.h"
extern char D_006EBCB0[];
extern char D_003E07A8[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillBCFlyingCharge_type(void)
{
    if (*(int *)D_006EBCB0 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBCB0, D_003E07A8, &D_003FC1B0);
    }
    return D_006EBCB0;
}
