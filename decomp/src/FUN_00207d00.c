/* Hypothesis: calls only when the global is zero. */
#include "../include/function_names.h"
extern int D_003F8B48;
extern int Skill_v3(void *, void *, int);

int SkillBatSwarm_v3(void *self, void *actor, int level)
{
    if (D_003F8B48)
        return 0;
    return Skill_v3(self, actor, level);
}
