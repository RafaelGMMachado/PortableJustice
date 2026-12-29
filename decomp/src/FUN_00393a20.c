#include "../include/function_names.h"
extern char D_006EBD30[];
extern char D_003E1350[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillSGSuperPunch_type(void)
{
    if (*(int *)D_006EBD30 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBD30, D_003E1350, &D_003FC1B0);
    }
    return D_006EBD30;
}
