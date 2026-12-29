/* FUN_00290a18: tres lacos de particulas (25, 20x2 e 30). Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[12]; } Mat34;
typedef struct { s32 on; s32 id; } Handle;
typedef struct { char pad0[0x14]; Handle h; Mat34 mtx; } Self;

extern u32 D_003F7278;
extern V3 D_004D5838;
extern char D_006C9A48[], D_006C9AA0[], D_006C9AF8[], D_006C9B50[];

extern s32 lib_fixunssfsi(f32);
extern void FUN_00143180(Mat34 *, V3 *, V3 *, f32);
extern s32 FUN_0018af88(s32);
extern s32 FUN_0018ac88(void);
extern void FUN_0018ad50(s32);
extern void FUN_0018ad88(s32);
extern void FUN_0018adc8(s32, Mat34 *);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 rndf(void)
{
    return (f32) (s32) rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline V3 *v3_normalize(V3 *v0)
{
    V3 *v = v0;
    f32 sum = v->x * v->x + v->y * v->y + v->z * v->z;
    u32 bits = *(u32 *)&sum;
    f32 var = (f32)bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    f32 sc = *(f32 *)&k;
    v->x = v->x * sc;
    v->y = v->y * sc;
    v->z = v->z * sc;
    return v;
}

/* v3_normalize com um uso a mais de v (nao gera codigo): o ponteiro passa o contador j
 * na alocacao e fica em s5 (0x00290FF0); j fica em s6. */
static inline V3 *v3_normalize_k(V3 *v0)
{
    V3 *v = v0;
    f32 sum = v->x * v->x + v->y * v->y + v->z * v->z;
    u32 bits = *(u32 *)&sum;
    f32 var = (f32)bits;
    s32 k;
    f32 sc;
    __asm__("" : : "r"(v));
    k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    sc = *(f32 *)&k;
    v->x = v->x * sc;
    v->y = v->y * sc;
    v->z = v->z * sc;
    return v;
}

static inline V3 *v3_normalize_d(V3 *v)
{
    f32 sum = v->x * v->x + v->y * v->y + v->z * v->z;
    u32 bits = *(u32 *)&sum;
    f32 var = (f32)bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    f32 sc = *(f32 *)&k;
    v->x = v->x * sc;
    v->y = v->y * sc;
    v->z = v->z * sc;
    return v;
}

static inline void v3_scale(V3 *r, V3 *v, f32 s)
{
    v3_set(r, v->x * s, v->y * s, v->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void WaterboltEffect_v3(Self *self, V3 *pos, V3 *dir)
{
    V3 p;       /* sp+0x00 */
    V3 vel;     /* sp+0x10 */
    V3 sum;     /* sp+0x20 */
    V3 t;       /* sp+0x30 */
    V3 a;       /* sp+0x40 */
    V3 b;       /* sp+0x50 */
    V3 c;       /* sp+0x60 */
    V3 e;       /* sp+0x70 */
    Handle *h = &self->h;
    f32 k;
    s32 i;
    s32 j;

    v3_set(&p, 0.0f, 1.0f, 0.0f);
    vel = *pos;
    sum = p;
    FUN_00143180(&self->mtx, &vel, &sum, 1.0f);
    v3_set(&p, 0.0f, 0.0f, 0.0f);
    __asm__(""); /* mantem os tres stores antes da carga de h->id */

    if (FUN_0018af88(h->id) == 0) {
        h->id = FUN_0018ac88();
        self->h.on = 1;
    }
    FUN_0018ad50(h->id);
    FUN_0018adc8(h->id, &self->mtx);

    for (i = 0; i < 25; i++) {
        k = rndf() * 10.0f + 5.0f;
        a.x = 2.0f * rndf() - 1.0f;
        a.y = 2.0f * rndf() - 1.0f;
        a.z = 2.0f * rndf() - 1.0f;
        t = *v3_normalize(&a);
        v3_scale(&vel, &t, k);
        p = vel;
        particle_add(D_006C9B50, &p, &D_004D5838, 0.0f);
    }

    FUN_0018ad88(h->id);
    v3_set(&vel, 0.0f, 0.0f, 0.0f);

    for (j = 0; j < 20; j++) {
        b.x = 2.0f * rndf() - 1.0f;
        b.y = 2.0f * rndf() - 1.0f;
        b.z = 2.0f * rndf() - 1.0f;
        t = *v3_normalize(&b);
        v3_scale(&sum, &t, rndf() * 6.0f);
        vel = sum;
        k = rndf() * 3.0f + 2.0f;
        c.x = 2.0f * rndf() - 1.0f;
        c.y = 2.0f * rndf() - 1.0f;
        c.z = 2.0f * rndf() - 1.0f;
        a = *v3_normalize(&c);
        v3_scale(&t, &a, k);
        v3_add(&sum, &t, pos);
        p = sum;
        particle_add(D_006C9A48, &p, &vel, 0.0f);

        a.x = 2.0f * rndf() - 1.0f;
        a.y = 2.0f * rndf() - 1.0f;
        a.z = 2.0f * rndf() - 1.0f;
        t = *v3_normalize_k(&a);
        v3_scale(&sum, &t, rndf() * 6.0f);
        vel = sum;
        k = rndf() * 3.0f + 2.0f;
        b.x = 2.0f * rndf() - 1.0f;
        b.y = 2.0f * rndf() - 1.0f;
        b.z = 2.0f * rndf() - 1.0f;
        a = *v3_normalize(&b);
        v3_scale(&t, &a, k);
        v3_add(&sum, &t, pos);
        p = sum;
        particle_add(D_006C9AF8, &p, &vel, 0.0f);
    }

    sum = *dir;
    v3_normalize_d(&sum);
    t = sum;
    t.z = 0.0f;
    t.x = sum.y;
    t.y = -sum.x;

    for (i = 0; i < 30; i++) {
        f32 w;
        f32 n;
        b = t;
        v3_scale(&a, &b, rndf() * 30.0f + -15.0f);
        vel = a;
        vel.z = rndf() * 10.0f;
        n = rndf() * 10.0f + 10.0f;
        b = sum;
        v3_scale(&a, &b, n);
        v3_add(&vel, &vel, &a);
        w = rndf() * 8.0f + -4.0f;
        e = t;
        v3_scale(&b, &e, w);
        v3_add(&a, pos, &b);
        p = a;
        p.z -= 5.0f;
        particle_add(D_006C9AA0, &p, &vel, 0.0f);
    }
}
