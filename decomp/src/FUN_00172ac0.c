#include "../include/function_names.h"
typedef unsigned char u8; typedef int s32; typedef float f32;
typedef struct { f32 x, y, z; } V3;
typedef struct { u8 v[8]; } Col8;
typedef struct { V3 dir; u8 pad[0x18]; Col8 c0; Col8 c1; s32 kind; } Light;
extern Light D_00576068;
extern void task_transformSceneLight(void);
extern void FUN_00172898(void);
extern f32 sqrtf(f32);

static inline void col_set(Col8 *c, s32 a, s32 b, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i)
{
    c->v[0] = a; c->v[1] = b; c->v[2] = d; c->v[3] = e;
    c->v[4] = f; c->v[5] = g; c->v[6] = h; c->v[7] = i;
}

void FUN_00172ac0(const V3 *dir, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 kind)
{
    V3 n = *dir;
    f32 inv = 1.0f / sqrtf(n.x * n.x + n.y * n.y + n.z * n.z);
    Light *l;

    n.x *= inv;
    n.y *= inv;
    n.z *= inv;
    D_00576068.dir = n;
    l = &D_00576068;
//BEGIN
    l->c1.v[0] = a; l->c1.v[1] = b; l->c1.v[2] = c; l->c1.v[3] = d; l->c1.v[4] = e; l->c1.v[5] = f; l->c1.v[6] = g; l->c1.v[7] = h;
    l->c0.v[0] = a; l->c0.v[1] = b; l->c0.v[2] = c; l->c0.v[3] = d; l->c0.v[4] = e; l->c0.v[5] = f; l->c0.v[6] = g; l->c0.v[7] = h;
//END
    l->kind = kind;
    task_transformSceneLight();
    FUN_00172898();
}
