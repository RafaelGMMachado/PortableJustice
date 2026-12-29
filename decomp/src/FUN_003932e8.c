#include "../include/function_names.h"
extern char D_006EBC50[];
extern char D_003E03C0[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillBCMartial_type(void)
{
    if (*(int *)D_006EBC50 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBC50, D_003E03C0, &D_003FC1B0);
    }
    return D_006EBC50;
}
