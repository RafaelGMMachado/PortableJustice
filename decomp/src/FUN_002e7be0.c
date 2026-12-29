/* Partícula no ponto médio entre os ossos 0 e 1 (nomes são hipóteses). */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern char D_006CC668[];
extern char D_006CC6C0[];
extern char D_006CC718[];

extern void FUN_00259670(void *, s32, V3 *);
extern void FUN_00155c80(V3 *, f32, void *, void *, void *, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_scale(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

void FUN_002e7be0(void *self)
{
    V3 a, b, mid, sum, half, d;

    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 0.0f, 0.0f);
    v3_set(&mid, 0.0f, 0.0f, 0.0f);
    FUN_00259670(self, 0, &a);
    FUN_00259670(self, 1, &b);
    v3_sub(&d, &b, &a);
    v3_scale(&half, &d, 0.5f);
    v3_add(&sum, &a, &half);
    mid = sum;
    FUN_00155c80(&mid, 3.0f, D_006CC718, D_006CC668, D_006CC6C0, 0);
}
