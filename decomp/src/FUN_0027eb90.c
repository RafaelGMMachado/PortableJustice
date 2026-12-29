#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { char *vt; } Obj;
typedef struct Self {
    Obj *alvo;              /* 0x00 */
    char pad4[0x10];
    s32 modo;               /* 0x14 */
    f32 f18;                /* 0x18 */
} Self;

extern struct { u32 seed; } D_003F7278;
extern char D_006C7DC0[];
extern char D_006C7E18[];
extern char D_006C7E70[];
extern V3 D_004D5838;

extern s32 lib_fixunssfsi(f32);
extern void particle_add(char *, V3 *, V3 *, f32);

static inline u32 rnd(void) {
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 rndf(void) { return (f32) (s32) rnd() * 0.000015258789f; }

static inline void vset(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void vmul(V3 *o, V3 *a, f32 k) { vset(o, a->x * k, a->y * k, a->z * k); }
static inline void vadd(V3 *o, V3 *a, V3 *b) { vset(o, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline f32 vdot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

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

static inline void vnorm(V3 *out, V3 *v) {
    vscale(v, rsqrtf(vdot(v, v)));
    *out = *v;
}

void GorilliaShockRifleEffect_v3(Self *self, V3 *pos, V3 *dir) {
    V3 v00;
    V3 v10;
    V3 v20;
    V3 v30;
    s32 i;

    if (self->modo == 1) {
        {
            Obj *o = self->alvo;
            VE *e = (VE *)(o->vt + 0x30);
            ((void (*)(void *, f32))e->fn)((char *)o + e->delta, self->f18);
        }
        for (i = 2; i >= 0; i--) {
            V3 *p = &v30;
            vrand(&v30);
            vscale(p, rsqrtf(vdot(&v30, &v30)));
            v20 = *p;
            vmul(&v10, &v20, 1.5f);
            vadd(&v00, pos, &v10);
            v10 = D_004D5838;
            particle_add(D_006C7DC0, &v00, &v10, 0.0f);
        }
    } else {
        f32 d;

        v00 = *dir;
        vnorm(&v10, &v00);
        d = 0.0f;
        for (i = 0; i < 10; i++) {
            vmul(&v20, &v00, d);
            vadd(&v10, pos, &v20);
            d += 2.0f;
            particle_add(D_006C7E18, &v10, &D_004D5838, 0.0f);
            if (i >= 5) {
                particle_add(D_006C7E70, &v10, &D_004D5838, 0.0f);
            }
        }
    }
}
