#include "../include/function_names.h"
int script_floatdiv(int a, float *p)
{
    union { float f; int i; } u;
    u.f = p[1] / p[2];
    return u.i;
}
