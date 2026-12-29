#include "../include/function_names.h"
extern char D_006EB910[];
extern char D_003DE010[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillSupersonicEvade_type(void)
{
    if (*(int *)D_006EB910 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EB910, D_003DE010, &D_003FC1B0);
    }
    return D_006EB910;
}
