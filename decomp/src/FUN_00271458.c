/* FUN_00271458: para cada um dos 4 pontos ativos, calcula a forca (0..1) e, se nao
 * zero, empurra o ponto na direcao do objeto. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Self {
    VEnt *vt;
    char pad4[0x114];
    V3 pos;          /* 0x118 */
    char pad124[0xC];
    V3 dir;          /* 0x130 */
    char pad13C[0x3C];
    f32 prev[4];     /* 0x178 */
    char pad188[0x34];
    V3 pt[4];        /* 0x1BC */
    char pad1EC[0x20];
    s32 active[4];   /* 0x20C */
} Self;

extern void FUN_001424a8(V3 *out, V3 *a, V3 *b);
extern void FUN_00270b18(Self *self, V3 *p, V3 *v);

static inline void *vcall(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vcallf(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3set(V3 *o, f32 x, f32 y, f32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

void FUN_00271458(Self *self) {
    V3 out;
    V3 dir;
    V3 d;
    s32 i;

    v3set(&out, 0.0f, 0.0f, 0.0f);
    v3set(&dir, self->dir.x, self->dir.y, self->dir.z);
    v3set(&d, 0.0f, 0.0f, 0.0f);

    for (i = 0; i < 4; i++) {
        if (self->active[i] != 0) {
            f32 f;
            f32 a;

            FUN_001424a8(&d, &self->pos, &self->pt[i]);
            f = (self->pt[i].z - d.z) * 39.0f * 0.125f;
            if (f < 0.0f)
                f = 0.0f;
            else if (f > 1.0f)
                f = 1.0f;
            a = vcallf(vcall(self, 42), 13);
            a *= vcallf(vcall(self, 42), 13);
            f *= a;
            if (f != 0.0f) {
                f32 k = f * 300.0f + (f - self->prev[i]) * 59.999996f * -0.5f;

                v3set(&out, dir.x * k, dir.y * k, dir.z * k);
                FUN_00270b18(self, &self->pt[i], &out);
            }
            self->prev[i] = f;
        }
    }
}
