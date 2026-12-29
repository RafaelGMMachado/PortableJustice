#include "../include/function_names.h"
struct O { float f0, f4, f8, fC, f10, f14, f18, f1C; };
extern int lib_fixsfdi(float f);

unsigned char FUN_00327f48(struct O *o, unsigned char k)
{
    int v = lib_fixsfdi(o->fC * k + o->f1C);

    return v < 0x100 ? v : 0xFF;
}
