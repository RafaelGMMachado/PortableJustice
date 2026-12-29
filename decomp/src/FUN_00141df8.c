/* FUN_00141df8: monta a rotacao 3x3 de `ang` em torno de `axis` (formula de Rodrigues). */
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

void FUN_00141df8(Mat34 *m, BYREF_PARAM(V3, axis), s16 ang)
{ BYREF_LOCAL(V3, axis)
    f32 xx = axis.x * axis.x;
    f32 yy = axis.y * axis.y;
    f32 zz = axis.z * axis.z;
    f32 c = FUN_00142c98(ang);
    f32 s = FUN_00142d50(ang);
    f32 t = 1.0f - c;

    m->m[0] = t * (xx - 1.0f) + 1.0f;
    m->m[1] = -axis.z * s + t * axis.x * axis.y;
    m->m[2] = axis.y * s + t * axis.x * axis.z;
    m->m[3] = axis.z * s + t * axis.x * axis.y;
    m->m[4] = t * (yy - 1.0f) + 1.0f;
    m->m[5] = -axis.x * s + t * axis.y * axis.z;
    m->m[6] = -axis.y * s + t * axis.x * axis.z;
    m->m[7] = axis.x * s + t * axis.y * axis.z;
    m->m[8] = t * (zz - 1.0f) + 1.0f;
}
