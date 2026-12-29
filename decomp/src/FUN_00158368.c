#include "../include/function_names.h"
struct P { float x, y, z; };
extern int D_003F7368;
extern float visibility_at(int, struct P *);
extern char D_005729E0[];
extern char D_00572A38[];

char *FUN_00158368(struct P *p)
{
    struct P v = *p;
    if (visibility_at(D_003F7368, &v) >= 0.999f)
        return D_005729E0;
    return D_00572A38;
}
