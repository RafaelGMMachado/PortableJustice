#include "../include/function_names.h"
extern char D_006EB810[];
extern char D_003DD668[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillMirrorImage_type(void)
{
    if (*(int *)D_006EB810 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EB810, D_003DD668, &D_003FC1B0);
    }
    return D_006EB810;
}
