#include "../include/function_names.h"
extern char D_003BEC68[];
extern void ProjectileEffect_construct(void *, int, int);

char *KeyRapidFireEffect_construct(char *o, int a1, int a2)
{
    float *p;
    ProjectileEffect_construct(o, a1, a2);
    p = *(float **)(o + 4);
    *(char **)(o + 0x10) = D_003BEC68;
    *p = 500.0f;
    return o;
}
