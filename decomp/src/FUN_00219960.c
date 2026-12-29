/* Hypothesis: calls only when the small-data global is zero. */
#include "../include/function_names.h"
asm(".extern D_003F8C3C, 4");
extern int D_003F8C3C;
extern int Skill_v3(void *, void *, int);

int SkillThrowTiara_v3(void *self, void *actor, int level)
{
    if (D_003F8C3C)
        return 0;
    return Skill_v3(self, actor, level);
}
