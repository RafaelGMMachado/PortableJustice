#include "../include/function_names.h"
struct O { char pad[0x210]; int w210; char pad2[0xc0]; char b2d4; char pad3[3]; int w2d8; };
void StandardBehavior_v1(struct O *o)
{
    o->w210 = 0;
    o->b2d4 = 1;
    o->w2d8 = 0;
}
