#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Bat {
    V3 pos;             /* 0x00 */
    V3 vel;             /* 0x0C */
    f32 speed;          /* 0x18 */
    f32 dist;           /* 0x1C: distancia ate o vizinho */
    s32 state;          /* 0x20 */
    s32 timer;          /* 0x24 */
    struct Bat *near;   /* 0x28: vizinho mais proximo */
} Bat;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Soma v a aceleracao acumulada. */
void FUN_00206fd8(Bat *self, V3 *acc, BYREF_PARAM(V3, v))
{ BYREF_LOCAL(V3, v)
    v3_set(acc, acc->x + v.x, acc->y + v.y, acc->z + v.z);
}
