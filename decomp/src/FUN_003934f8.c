#include "../include/function_names.h"
extern char D_006EBC90[];
extern char D_003E0690[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillBCScream_type(void)
{
    if (*(int *)D_006EBC90 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBC90, D_003E0690, &D_003FC1B0);
    }
    return D_006EBC90;
}
