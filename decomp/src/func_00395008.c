#include "../include/function_names.h"
struct P { int a, b; };

struct P *Creature_v15(struct P *d, char *s)
{
    *d = *(struct P *)(s + 0x214);
    return d;
}
