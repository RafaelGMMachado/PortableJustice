#include "../include/function_names.h"
extern double lib_fptodp(float);
extern double lib_floor(double);
extern float lib_dptofp(double);

int script_floatfract(int a, float *p)
{
    union { float f; int i; } u;
    float x = p[1];
    u.f = x - lib_dptofp(lib_floor(lib_fptodp(x)));
    return u.i;
}
