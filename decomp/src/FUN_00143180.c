#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[12]; } Mat34;

s32 lib_fixunssfsi(f32);

static inline void v3_clear(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_normalize(V3 *v) {
    f32 sum = v->x * v->x + v->y * v->y + v->z * v->z;
    u32 bits = *(u32 *)&sum;
    f32 var = (f32)bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    f32 sc = *(f32 *)&k;
    v->x = v->x * sc;
    v->y = v->y * sc;
    v->z = v->z * sc;
}

static inline void v3_cross(V3 *r, V3 *a, V3 *b) {
    v3_clear(r);
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

void FUN_00143180(Mat34 *out, BYREF_PARAM(V3, pos), BYREF_PARAM(V3, dir), f32 scale) { BYREF_LOCAL(V3, pos) BYREF_LOCAL(V3, dir)
    V3 up;
    V3 side;
    V3 t;

    v3_normalize(&dir);
    up = dir;
    v3_set(&up, 0.0f, 0.0f, 1.0f);
    v3_clear(&side);
    v3_cross(&t, &dir, &up);
    side = t;
    v3_normalize(&side);
    t = side;
    v3_cross(&t, &side, &dir);
    up = t;
    out->m[0] = scale * side.x;
    out->m[1] = scale * side.y;
    out->m[2] = scale * side.z;
    out->m[3] = scale * dir.x;
    out->m[4] = scale * dir.y;
    out->m[5] = scale * dir.z;
    out->m[6] = scale * up.x;
    out->m[7] = scale * up.y;
    out->m[8] = scale * up.z;
    out->m[9] = pos.x;
    out->m[10] = pos.y;
    out->m[11] = pos.z;
}
