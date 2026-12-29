#include "../include/function_names.h"
struct P { int a, b; };

void Creature_v14(char *o, struct P *p)
{
    *(struct P *)(o + 0x214) = *p;
}
