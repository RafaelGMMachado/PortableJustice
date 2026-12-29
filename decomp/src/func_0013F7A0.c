/* Flag test on the word at +0xC.  The mask goes through a variable: the tree
   folder turns `(x & 1) == 0` into a shift + xori + andi (rule mask-var-test). */
#include "../include/function_names.h"
struct Obj { char pad[0xC]; int flags; };

int EffectImmunities_v7(struct Obj *o)
{
    int m = o->flags & 1;
    return m == 0;
}
