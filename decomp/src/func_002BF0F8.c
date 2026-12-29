#include "../include/function_names.h"
struct O { char pad[0x2d4]; signed char b2d4; };
char *StandardBehavior_v9(struct O *o)
{
    if (o->b2d4 == 2) return (char *)o + 0x274;
    return (char *)o + 0x214;
}
