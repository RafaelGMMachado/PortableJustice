#include "../include/function_names.h"
struct VEnt { short delta; short index; void (*fn)(void *, int); };
struct Obj { int a, b; struct VEnt *vt; };
extern char D_00575A21[];
extern char D_003F7228[];
extern int lib_strcasecmp(char *a, char *b);

int EffectProjectileRemnant_v2(struct Obj *arg0)
{
    if (lib_strcasecmp(D_00575A21, D_003F7228) == 0 || lib_strcasecmp(D_00575A21 - 9, D_003F7228) == 0) {
        if (arg0)
            arg0->vt[21].fn((char *)arg0 + arg0->vt[21].delta, 3);
        return 0;
    }
    return 1;
}
