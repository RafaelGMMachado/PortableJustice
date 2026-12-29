#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct {
    char pad0[0x1C];
    s32 on;                /* 0x1C */
    char pad20[0xC];
    V3 to;                 /* 0x2C */
    V3 from;               /* 0x38 */
} Self;

extern struct { u32 seed; } D_003F7278;
extern s32 D_003FAC0C;
extern f32 sqrtf(f32);      /* FUN_0036e610 */
extern s32 lib_fixunssfsi(f32);
#ifdef __mips__
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern void FUN_0018c398(V3 *, V3 *, u8, u8, u8, u8, u8, u8, u8, u8, f32);
#define SPARK(p, s) FUN_0018c218(p, 10.0f, s, 0x5C, 0x80, 0xC4, 0x19, D_003FAC0C, 0, 0)
#define RAY(a, b) FUN_0018c398(a, b, 100, 100, 200, 64, 0, 0, 255, 0, 0.0f)
#else
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern void FUN_0018c398(BYREF(V3), BYREF(V3), f32, u8, u8, u8, u8, u8, u8, u8, u8);
#define SPARK(p, s) FUN_0018c218(BYREF_ARG(*(p)), 10.0f, s, 0x5C, 0x80, 0xC4, 0x19, D_003FAC0C, 0, 0)
#define RAY(a, b) FUN_0018c398(BYREF_ARG(*(a)), BYREF_ARG(*(b)), 0.0f, 100, 100, 200, 64, 0, 0, 255, 0)
#endif

static inline f32 fmax_(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a > b ? a : b;
#endif
}

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}
static inline f32 rndf(void) { return (f32) (s32) rnd() * 0.000015258789f; }
static inline void vset(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void vmul(V3 *o, V3 *a, f32 k) { vset(o, a->x * k, a->y * k, a->z * k); }
static inline void vadd(V3 *o, V3 *a, V3 *b) { vset(o, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void vsub(V3 *o, V3 *a, V3 *b) { vset(o, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline f32 vdot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline void vrand(V3 *v)
{
    v->x = 2.0f * rndf() - 1.0f;
    v->y = 2.0f * rndf() - 1.0f;
    v->z = 2.0f * rndf() - 1.0f;
}
static inline f32 rsqrtf(f32 sum)
{
    u32 bits = *(u32 *) &sum;
    f32 var = (f32) bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    return *(f32 *) &k;
}
static inline void vscale(V3 *v, f32 k) { v->x = v->x * k; v->y = v->y * k; v->z = v->z * k; }
static inline void vnorm(V3 *out, V3 *v)
{
    vscale(v, rsqrtf(vdot(v, v)));
    *out = *v;
}

static inline f32 len2d(V3 *v) { return v->x * v->x + v->y * v->y; }
static inline void vsubf(V3 *o, V3 *a, V3 *b) { f32 x = a->x - b->x; f32 y = a->y - b->y; f32 z = a->z - b->z; o->x = x; o->y = y; o->z = z; }
static inline V3 vsubr(V3 *a, V3 *b) { V3 r; vset(&r, a->x - b->x, a->y - b->y, a->z - b->z); return r; }
static inline void vsetp(V3 *o, f32 x, f32 y, f32 z) { o->y = y; o->z = z; o->x = x; }
static inline void vsub2(V3 *o, V3 *a, V3 *b) { vsetp(o, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void sub3(f32 *x, f32 *y, f32 *z, V3 *a, V3 *b) { *x = a->x - b->x; *y = a->y - b->y; *z = a->z - b->z; }

void EffectLaserVision_v1(Self *self)
{
    V3 d;
    V3 p;
    V3 off;
    V3 u;
    V3 r;
    V3 a;
    V3 r2;
    V3 b;
    f32 len;
    f32 s;
    f32 t;
    f32 step;
    s32 j;

    if (self->on > 0) {
        { f32 x, y, z; sub3(&x, &y, &z, &self->to, &self->from); d.y = y; d.z = z; d.x = x; }
        len = sqrtf(len2d(&d)) + 36.0f;
        vnorm(&p, &d);
        s = 1.0f;
        step = 5.0f / len;
        for (t = 0.0f; t < len; t += 5.0f) {
            vmul(&off, &d, t);
            vadd(&p, &self->from, &off);
            SPARK(&p, fmax_(5000.0f, s * 20000.0f));
            s -= step;
        }
        for (j = 44; j >= 0; j--) {
            { V3 *pr = &r; vrand(&r); vscale(pr, rsqrtf(vdot(&r, &r))); u = *pr; }
            vmul(&p, &u, 5.0f);
            p.z *= 0.1f;
            { V3 *pr = &r2; vrand(&r2); vscale(pr, rsqrtf(vdot(&r2, &r2))); a = *pr; }
            vmul(&u, &a, 0.0f);
            vadd(&a, &self->from, &p);
            vadd(&b, &self->to, &u);
            RAY(&a, &b);
        }
    }
}
