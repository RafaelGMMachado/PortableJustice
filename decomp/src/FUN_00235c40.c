/* Hypothesis: calls the member destructor when set. */
#include "../include/function_names.h"
struct O { char p[0x3C]; int f3C; };
extern void FUN_001f7d58(void *);

void SpellExplodingBowShot_v5(struct O *o)
{
    if (o->f3C)
        FUN_001f7d58((char *)o + 0x40);
}
