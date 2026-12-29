#include "../include/function_names.h"
extern char D_006EBC10[];
extern char D_003E0148[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillGothamGirl_type(void)
{
    if (*(int *)D_006EBC10 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBC10, D_003E0148, &D_003FC1B0);
    }
    return D_006EBC10;
}
