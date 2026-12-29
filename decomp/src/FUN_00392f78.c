#include "../include/function_names.h"
extern char D_006EBBF0[];
extern char D_003E0038[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillBullseye_type(void)
{
    if (*(int *)D_006EBBF0 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBBF0, D_003E0038, &D_003FC1B0);
    }
    return D_006EBBF0;
}
