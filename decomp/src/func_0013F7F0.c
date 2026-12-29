/* Copies the flag word at +0xC and returns 0. */
#include "../include/function_names.h"
struct Obj { char pad[0xC]; int flags; };

int EffectImmunities_v19(struct Obj *a, struct Obj *b)
{
    a->flags = b->flags;
    return 0;
}
