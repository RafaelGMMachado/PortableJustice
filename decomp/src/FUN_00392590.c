#include "../include/function_names.h"
extern char D_006EBAD0[];
extern char D_003DF588[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillGeyser_type(void)
{
    if (*(int *)D_006EBAD0 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBAD0, D_003DF588, &D_003FC1B0);
    }
    return D_006EBAD0;
}
