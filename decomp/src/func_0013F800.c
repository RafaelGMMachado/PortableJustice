/* Hypothesis: clears a three-word vector and some flag bits. */
#include "../include/function_names.h"
struct V3 { int x, y, z; };
struct Target { char pad[0x10]; unsigned int flags; struct V3 v; };

void EffectImmunities_v3(char *self, struct Target *t)
{
    if (*(int *)(self + 0xC) & 0x10) {
        struct V3 zero;
        unsigned int flags = t->flags;
        zero.x = 0; zero.y = 0; zero.z = 0;
        t->v = zero;
        t->flags = flags & 0x83E0FFFF;
    }
}
