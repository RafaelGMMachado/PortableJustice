#include "../include/function_names.h"
extern char D_006EBA90[];
extern char D_003DF270[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillRainingArrows_type(void)
{
    if (*(int *)D_006EBA90 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBA90, D_003DF270, &D_003FC1B0);
    }
    return D_006EBA90;
}
