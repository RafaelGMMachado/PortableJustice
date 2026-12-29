#include "../include/function_names.h"
extern char D_006EBCF0[];
extern char D_003E0F30[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillSGFlyingStrike_type(void)
{
    if (*(int *)D_006EBCF0 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBCF0, D_003E0F30, &D_003FC1B0);
    }
    return D_006EBCF0;
}
