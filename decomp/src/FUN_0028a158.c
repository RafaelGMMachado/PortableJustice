#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

extern char D_006C9260[];
extern char D_004D5838[];

extern void FUN_00155788(V3 *, char *, char *, f32);

void SpaceLaserTurretParticleEffect_v2(void *self, V3 *pos)
{
    V3 v;

    v = *pos;
    FUN_00155788(&v, D_006C9260, D_004D5838, 1.5f);
}
