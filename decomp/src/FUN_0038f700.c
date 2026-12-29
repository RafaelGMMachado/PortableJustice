#include "../include/function_names.h"
extern char D_006EB5C0[];
extern char D_003DBDF8[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillGrappleClaw_type(void)
{
    if (*(int *)D_006EB5C0 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EB5C0, D_003DBDF8, &D_003FC1B0);
    }
    return D_006EB5C0;
}
