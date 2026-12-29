#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef struct Self {
    struct VE *vt;
    char pad4[0x490 - 4];
    s32 frame;
    char pad494[0x4A8 - 0x494];
    s32 f4A8;
    char pad4AC[0x4C8 - 0x4AC];
    s32 f4C8;
} Self;

typedef void (*SetColor)(void *, V3 *);

extern V3 D_006CCA70;
extern V3 D_006CCAA0;
extern char D_003E8CF8[];

extern void FUN_002f3a10(Self *);
extern void FUN_002cae10(Self *, void *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void FUN_002f5e88(Self *self)
{
    V3 col;
    V3 a;
    V3 b;
    f32 t = (f32)self->frame / 24.0f;
    struct VE *e = (struct VE *)((char *)self->vt + 0x10);
    char *obj = (char *)self + e->d;

    v3_scale(&a, &D_006CCA70, 1.0f - t);
    v3_scale(&b, &D_006CCAA0, t);
    v3_add(&col, &a, &b);
    ((SetColor)e->f)(obj, &col);
    if (24.0f <= (f32)self->frame) {
        self->f4A8 = 0;
        self->f4C8 = 0;
        FUN_002f3a10(self);
        FUN_002cae10(self, D_003E8CF8);
    }
}
