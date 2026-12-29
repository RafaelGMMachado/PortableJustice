#include "../include/function_names.h"
struct Obj { char pad[0x88]; char b88; };

int CheckPoint_v28(struct Obj *o, char *buf)
{
    char *start = buf;
    *buf++ = o->b88;
    return buf - start;
}
