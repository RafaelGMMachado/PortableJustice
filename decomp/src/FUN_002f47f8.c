/* Desce ate um ponto fixo em 24 quadros e depois encerra o estado. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(); } VEnt;
typedef struct Self {
    VEnt *vt;
    char pad4[0x490];
    s32 t;          /* 0x494 */
    char pad498[0xC];
    s32 f4A4;
    char pad4A8[0x24];
    s32 f4CC;
    V3 start;       /* 0x4D0 */
    char pad4DC[0xC0];
    char f59C[4];
} Self;

extern V3 D_006CCA70;
extern char D_003E8BD8[];
extern char D_003E8D20[];
extern char D_003E8D30[];

extern void FUN_002cae10(Self *self, char *name);
extern void FUN_001a5a88(char *a, char *b, void *obj, f32 v);
extern void FUN_001a5b60(char *a, void *obj);
extern void FUN_002f4950(Self *self);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) {
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_scale(V3 *r, V3 *v, f32 k) {
    v3_set(r, v->x * k, v->y * k, v->z * k);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b) {
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void FUN_002f47f8(Self *self) {
    V3 pos, a, b;
    f32 k = (f32)self->t / 24.0f;

    VEnt *e = &self->vt[2];
    char *o = (char *)self + e->delta;

    v3_scale(&a, &self->start, 1.0f - k);
    v3_scale(&b, &D_006CCA70, k);
    v3_add(&pos, &a, &b);
    ((void (*)(void *, V3 *))e->fn)(o, &pos);
    if ((f32)self->t == 12.0f) {
        FUN_002cae10(self, D_003E8BD8);
    }
    if ((f32)self->t >= 24.0f) {
        self->f4CC = 1;
        FUN_001a5a88(D_003E8D20, D_003E8D30, self, 1.0f);
        FUN_001a5b60(self->f59C, self);
        self->f4A4 = 0;
        FUN_002f4950(self);
    }
}
