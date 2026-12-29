#include "../include/function_names.h"
extern char D_006EBA50[];
extern char D_003DEE00[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillExplodingBowShot_type(void)
{
    if (*(int *)D_006EBA50 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBA50, D_003DEE00, &D_003FC1B0);
    }
    return D_006EBA50;
}
