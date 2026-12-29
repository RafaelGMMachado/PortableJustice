#include "../include/function_names.h"
extern char D_006EB640[];
extern char D_003DC3A8[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillLassoCapture_type(void)
{
    if (*(int *)D_006EB640 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EB640, D_003DC3A8, &D_003FC1B0);
    }
    return D_006EB640;
}
