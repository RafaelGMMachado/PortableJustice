/* Hash getter. */
#include "../include/function_names.h"
struct Key { int x0; int a; int b; int c; int h; };

int StandardModel_v2(struct Key *k)
{
    return k->h;
}
