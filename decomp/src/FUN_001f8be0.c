#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct { char pad00[0x10]; /* 0x10 */ s32 count; } Path;

extern void FUN_001f8018(Path *, s32, V3 *, V3 *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

V3 *FUN_001f8be0(V3 *out, Path *self, s32 a)
{
    V3 p, d, t, c;

    v3_set(&p, 0.0f, 0.0f, 0.0f);
    v3_set(&d, 0.0f, 0.0f, 0.0f);
    FUN_001f8018(self, a, &p, &d);
    c = d;
    v3_mul(&t, &c, (f32)(self->count - 3));
    v3_add3(out, &p, &t);
    return out;
}
