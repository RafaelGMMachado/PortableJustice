#include "../include/function_names.h"
extern float amx_float_to_radians(float, int);
extern double lib_fptodp(float);
extern double lib_cos(double);
extern float lib_dptofp(double);

int script_floatcos(int a, float *p)
{
    union { float f; int i; } u;
    u.f = lib_dptofp(lib_cos(lib_fptodp(amx_float_to_radians(p[1], *(int *)(p + 2)))));
    return u.i;
}
