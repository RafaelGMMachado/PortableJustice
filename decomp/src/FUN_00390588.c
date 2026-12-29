#include "../include/function_names.h"
extern char D_006EB720[];
extern char D_003DCDA8[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillMindControl_type(void)
{
    if (*(int *)D_006EB720 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EB720, D_003DCDA8, &D_003FC1B0);
    }
    return D_006EB720;
}
