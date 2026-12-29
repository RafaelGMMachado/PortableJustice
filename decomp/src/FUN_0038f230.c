#include "../include/function_names.h"
extern char D_006EB550[];
extern char D_003DB9C0[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillBatarang_type(void)
{
    if (*(int *)D_006EB550 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EB550, D_003DB9C0, &D_003FC1B0);
    }
    return D_006EB550;
}
