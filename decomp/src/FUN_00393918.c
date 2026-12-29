#include "../include/function_names.h"
extern char D_006EBD10[];
extern char D_003E11E8[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillSGHeatVision_type(void)
{
    if (*(int *)D_006EBD10 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBD10, D_003E11E8, &D_003FC1B0);
    }
    return D_006EBD10;
}
