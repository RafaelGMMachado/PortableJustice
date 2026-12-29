/* FUN_00397e50 (PhProp): construtor do estado fisico (vetores, quaternio e duas matrizes 3x3 zerados). Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned int u32; typedef int s32; typedef float f32;

typedef struct V3 { s32 x, y, z; } V3;
typedef struct Quat { s32 x, y, z, w; } Quat;
typedef struct M3 { f32 m[9]; } M3;

typedef struct PhState {
    void *vt;
    V3 v04;
    V3 v10;
    Quat q1C;
    V3 v2C;
    V3 v38;
    M3 m44;
    M3 m68;
    V3 v8C;
} PhState;

extern void *lib_memset(void *, s32, u32);

static inline void v3_zero(V3 *p) {
    p->x = 0;
    p->y = 0;
    p->z = 0;
}

static inline void quat_zero(Quat *q) {
    q->x = 0;
    q->y = 0;
    q->z = 0;
    q->w = 0;
}

PhState *FUN_00397e50(PhState *self) {
    v3_zero(&self->v04);
    v3_zero(&self->v10);
    quat_zero(&self->q1C);
    v3_zero(&self->v2C);
    v3_zero(&self->v38);
    lib_memset(&self->m44, 0, sizeof(M3));
    lib_memset(&self->m68, 0, sizeof(M3));
    v3_zero(&self->v8C);
    return self;
}
