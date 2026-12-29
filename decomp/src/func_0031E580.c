#include "../include/function_names.h"
extern float D_003FAC5C;

int Player1_v27(int a, float *p)
{
    float *q = p;
    p++;
    D_003FAC5C = p[-1];
    return (char *)p - (char *)q;
}
