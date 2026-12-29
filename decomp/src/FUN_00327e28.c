#include "../include/function_names.h"
struct O { float f0, f4, f8, fC, f10, f14, f18, f1C; };
extern int lib_fixsfdi(float f);

unsigned char FUN_00327e28(struct O *o, unsigned char k)
{
    int v = lib_fixsfdi(o->f0 * k + o->f10);

    if (v > 0xFF) {
        v = 0xFF;
    } else if (v < 0) {
        v = 0;
    }
    return v;
}
