/* Hypothesis: tail wrapper. */
#include "../include/function_names.h"
extern int Skill_v3(void *, void *, int);

int SkillLassoSpin_v3(void *self, void *actor, int level)
{
    return Skill_v3(self, actor, level);
}
