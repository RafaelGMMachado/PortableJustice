#include "../include/function_names.h"
extern char D_006EBB50[];
extern char D_003DFA08[];
extern char D_003FC1B0;
void Skill_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SkillMaceThrow_type(void)
{
    if (*(int *)D_006EBB50 == 0) {
        Skill_type();
        __si_type_info_construct(D_006EBB50, D_003DFA08, &D_003FC1B0);
    }
    return D_006EBB50;
}
