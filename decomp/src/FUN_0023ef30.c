/* Hypothesis: calls only when a field is zero. */
#include "../include/function_names.h"
struct O { char p[0x3DC]; int f3DC; };
extern int Skill_v3(void *, void *, int);

int SkillNthDegree_v3(void *a, struct O *b, int level)
{
    if (b->f3DC)
        return 0;
    return Skill_v3(a, b, level);
}
