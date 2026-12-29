/* Hypothesis: scales a float of the second object when a flag is set. */
#include "../include/function_names.h"
extern int handle_target(void *);
extern int actor_get_flags(int);

void EffectTakeLittlePlayerDamage_v3(char *self, char *o)
{
    if (actor_get_flags(handle_target(o + 4)) & 0x100000)
        *(float *)(o + 8) *= *(float *)(self + 0xC);
}
