#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 x, y, z; } V3;
typedef struct { s32 group; u16 unk4; u16 pad6; s32 count; s32 unkC; s32 cost; s32 pad14[3]; f32 gravity; } Emitter;

s32 lib_fixunssfsi(f32);
f32 FUN_00142c98(s32);
f32 FUN_00142d50(s32);
void particle_add(Emitter *, V3 *, V3 *, f32);

extern u32 D_003F7278;
extern Emitter D_006C9208;

static inline u32 rnd(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 rndf(void) {
    return (f32) (s32) rnd() * 0.000015258789f;
}

static inline void vset(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void vmul(V3 *o, V3 *a, f32 k) {
    o->x = a->x * k;
    o->y = a->y * k;
    o->z = a->z * k;
}

static inline f32 vdot(V3 *a, V3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vrand(V3 *v) {
    v->x = 2.0f * rndf() - 1.0f;
    v->y = 2.0f * rndf() - 1.0f;
    v->z = 2.0f * rndf() - 1.0f;
}

static inline f32 rsqrtf(f32 sum) {
    u32 bits = *(u32 *) &sum;
    f32 var = (f32) bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    return *(f32 *) &k;
}

static inline void vscale(V3 *v, f32 k) {
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static inline void v3_normalize(V3 *v) {
    vscale(v, rsqrtf(vdot(v, v)));
}

void SpaceCannonParticleEffect_v5(void *self, V3 *pos, V3 *dir) {
    V3 v00;
    V3 v10;
    V3 v20;
    V3 v30;
    V3 v40;
    V3 v50;
    V3 v60;
    V3 v70;
    V3 v80;
    s32 i;

    for (i = 0; i < 20; i++) {
        V3 *p = &v20; /* v20 lido direto na soma e por ponteiro na escala: casa com o original */
        vrand(&v20);
        vscale(p, rsqrtf(vdot(&v20, &v20)));
        v10 = *p;
        vmul(&v00, &v10, 20.0f);
        particle_add(&D_006C9208, pos, &v00, 0.0f);
    }
    vset(&v00, 0.0f, 0.0f, 0.0f);
    v10 = *dir;
    v3_normalize(&v10);
    v30 = v10;
    for (i = 0; i < 0xFFFE; i += 0x5DC) {
        vset(&v40, FUN_00142c98(i), FUN_00142d50(i), FUN_00142d50(i));
        vmul(&v30, &v40, 65.0f);
        vset(&v50, FUN_00142c98(i), -FUN_00142d50(i), FUN_00142d50(i));
        vmul(&v40, &v50, 65.0f);
        vset(&v80, 0.0f, 0.0f, 0.0f);
        do {
            vrand(&v80);
        } while (vdot(&v80, &v80) > 1.0f);
        v70 = v80;
        vmul(&v60, &v70, 4.0f);
        vset(&v50, pos->x + v60.x, pos->y + v60.y, pos->z + v60.z);
        v00 = v50;
        particle_add(&D_006C9208, &v00, &v30, 0.0f);
        particle_add(&D_006C9208, &v00, &v40, 0.0f);
    }
}
