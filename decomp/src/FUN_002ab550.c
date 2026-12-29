#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Self {
    char *vt;               /* 0x000 */
    char pad4[0x148];
    s8 estado;              /* 0x14C */
} Self;

extern struct { u32 seed; } D_003F7278;
extern void Breakable_v24(Self *);
extern void FUN_00259670(Self *, s32, V3 *);
extern s32 lib_fixunssfsi(f32);
#ifdef __mips__
extern void FUN_0018c398(V3 *, V3 *, u8, u8, u8, u8, u8, u8, u8, u8, f32);
#define RAIO(a, b) FUN_0018c398(a, b, 50, 50, 12, 128, 255, 0, 0, 64, 0.0f)
#else
extern void FUN_0018c398(V3 *, V3 *, f32, u8, u8, u8, u8, u8, u8, u8, u8);
#define RAIO(a, b) FUN_0018c398(a, b, 0.0f, 50, 50, 12, 128, 255, 0, 0, 64)
#endif

static inline V3 *vpos(Self *o) {
    VE *e = (VE *)(o->vt + 8);
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 rnd(void) {
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}
static inline f32 rndf(void) { return (f32) (s32) rnd() * 0.000015258789f; }
static inline void vset(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void vmul(V3 *o, V3 *a, f32 k) { vset(o, a->x * k, a->y * k, a->z * k); }
static inline void vadd(V3 *o, V3 *a, V3 *b) { vset(o, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void vsub(V3 *o, V3 *a, V3 *b) { vset(o, a->x - b->x, a->y - b->y, a->z - b->z); }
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
static inline void vscale(V3 *v, f32 k) { v->x = v->x * k; v->y = v->y * k; v->z = v->z * k; }
static inline void vnorm(V3 *out, V3 *v) {
    vscale(v, rsqrtf(vdot(v, v)));
    *out = *v;
}

void ScientificTank_v24(Self *self) {
    Breakable_v24(self);
    if (self->estado == 0x45) {
        s32 i;

        for (i = 0; i < 12; i++) {
            V3 p;
            V3 pos;
            V3 dir;
            V3 d;
            V3 off;
            V3 n;
            V3 b;
            s32 j;

            vset(&p, 0.0f, 0.0f, 0.0f);
            FUN_00259670(self, i, &p);
            pos = *vpos(self);
            pos.z = p.z;
            vsub(&d, &p, &pos);
            vnorm(&dir, &d);
            vmul(&off, &dir, 175.0f);
            vadd(&d, &p, &off);
            for (j = 14; j >= 0; j--) {
                V3 *pn = &n;

                vrand(&n);
                vscale(pn, rsqrtf(vdot(&n, &n)));
                off = *pn;
                vadd(&n, &p, &off);
                vadd(&b, &d, &off);
                RAIO(&n, &b);
            }
        }
    }
}
