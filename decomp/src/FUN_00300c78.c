/* FUN_00300c78: em pontos alternados do modelo do objeto, emite duas particulas em
 * direcoes aleatorias. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat43 { f32 m[4][3]; } Mat43;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

extern u32 D_003F7278;
extern s32 D_003F736C;
extern s32 D_003F7EA8;
extern char D_006CCC20[];
extern V3 D_004D5838;

extern s32 FUN_00180d48(void *);
extern void *lib_memset(void *p, s32 c, s32 n);
extern void FUN_00259510(void *self, Mat43 *m);
extern void FUN_00181338(void *model, Mat43 *m, s32 i, V3 *out, f32 k, f32 *w);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline void *vcall(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 rnd(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void) {
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void randdir(V3 *out) {
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x) {
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_scale(V3 *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3mul(V3 *out, V3 *a, f32 k) {
    v3set(out, a->x * k, a->y * k, a->z * k);
}

static inline void v3sum(V3 *out, V3 *a, V3 *b) {
    v3set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

void FUN_00300c78(void *self) {
    Mat43 m;
    V3 base;
    V3 pos;
    V3 t;
    V3 off;
    V3 n;
    V3 dir;
    f32 w;
    s32 i, j;
    s32 count;

    count = FUN_00180d48(vcall(vcall(self, 39), 2));
    lib_memset(&m, 0, sizeof(m));
    FUN_00259510(self, &m);
    D_003F7EA8 = 0;
    w = 0.0f;
    v3set(&base, 0.0f, 0.0f, 0.0f);
    v3set(&pos, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < count; i++) {
        if (((D_003F736C & 1) && (i & 1)) || (((D_003F736C ^ 1) & 1) && ((i ^ 1) & 1))) {
            FUN_00181338(vcall(vcall(self, 39), 2), &m, i, &base, 1.0f, &w);
            for (j = 0; j < 2; j++) {
                V3 *p = &dir;

                randdir(&dir);
                v3_scale(p, invsqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z));
                n = *p;
                v3mul(&off, &n, 6.0f);
                v3sum(&t, &off, &base);
                pos = t;
                particle_add(D_006CCC20, &pos, &D_004D5838, 0.0f);
            }
        }
    }
    D_003F7EA8 = 1;
}
