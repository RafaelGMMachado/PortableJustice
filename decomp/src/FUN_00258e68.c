#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 d; s16 i; V3 *(*f)(void *); } VEnt;
typedef struct { VEnt *vt; } Obj;

extern s8 D_003F7D91;
extern s8 D_003FAF64;
extern V3 D_006BC900;
extern V3 D_005CE810[];

static inline V3 get_pos(Obj *self)
{
    VEnt *e = &self->vt[1];
    return *e->f((char *)self + e->d);
}

f32 FUN_00258e68(Obj *self)
{
    V3 p = get_pos(self);
    f32 best = 1.44e14f;

    if (D_003F7D91) {
        f32 dx = p.x - D_006BC900.x;
        f32 dy = p.y - D_006BC900.y;
        f32 dz = p.z - D_006BC900.z;
        best = dx * dx + dy * dy + dz * dz;
    } else {
        s32 i;
        for (i = 0; i < D_003FAF64; i++) {
            V3 *q = &D_005CE810[i];
            f32 dx = p.x - q->x;
            f32 dy = p.y - q->y;
            f32 dz = p.z - q->z;
            f32 d = dx * dx + dy * dy + dz * dz;
            if (d < best)
                best = d;
        }
    }
    return best;
}
