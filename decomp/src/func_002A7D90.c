#include "../include/function_names.h"
struct Obj { char pad[0x5c]; int w5c; };
int PlanerForceField_v28(struct Obj *o, int *buf)
{
    int *start = buf;
    *buf++ = o->w5c;
    return (char *)buf - (char *)start;
}
