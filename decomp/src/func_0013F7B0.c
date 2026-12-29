/* Flag test on the word at +0xC.  The mask goes through a variable: the tree
   folder turns `(x & 2) == 0` into a shift + xori + andi (rule mask-var-test). */
#include "../include/function_names.h"
struct Obj { char pad[0xC]; int flags; };

int EffectImmunities_v8(struct Obj *o)
{
    int m = o->flags & 2;
    return m == 0;
}
