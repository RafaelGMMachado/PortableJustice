/* Hash getter. */
#include "../include/function_names.h"
struct Key { int x0; int a; int b; int c; int h; };

int EffectSwoosh_v23(struct Key *k)
{
    return k->h;
}
