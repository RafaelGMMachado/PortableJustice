#include "../include/function_names.h"
int script_floatabs(int a, float *p)
{
    union { float f; int i; } u;
    float x = p[1];
    if (!(x >= 0.0f))
        x = -x;
    u.f = x;
    return u.i;
}
