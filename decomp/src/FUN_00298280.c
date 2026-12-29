#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

extern char D_003F9878[];
extern char D_003E49F8[];

extern void FUN_001a5a38(char *, char *, V3 *, f32);

void FUN_00298280(V3 *pos)
{
    V3 v;

    v = *pos;
    FUN_001a5a38(D_003F9878, D_003E49F8, &v, 1.0f);
}
