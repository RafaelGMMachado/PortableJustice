/* FUN_0012cb90: efeito preso a um personagem; apaga o alfa no fim, escolhe o
 * ponto da animacao de altura mais proxima e solta particulas ali (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Self {
    char pad00[4];
    s32 handle;          /* 0x04 */
    VEnt *vt;            /* 0x08 */
    s32 total;           /* 0x0C */
    s32 t;               /* 0x10 */
    f32 z;               /* 0x14 */
} Self;

extern struct { u32 seed; } D_003F7278;
extern V3 D_004D5838;
extern char D_004D5050[];

extern void *handle_target(s32 *);
extern s32 FUN_00180d48(void *);
extern void FUN_00180f88(void *, void *, V3 *, void *, s32, V3 *, f32 *, s32, f32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 lib_fixunssfsi(f32);
extern f32 fabsf(f32);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 vuint(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((u32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vfloat(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

/* cor & 0x00FFFFFF com a mascara como primeiro operando do and: em C o cse a
 * passa para o segundo (2 diferencas). */
static inline u32 rgb24(u32 c)
{
    u32 r;

#ifdef __mips__
    __asm__("and %0,%1,%2" : "=r"(r) : "r"(0xFFFFFF), "r"(c));
#else
    r = c & 0xFFFFFF;
#endif
    return r;
}

static inline void vcolor(void *o, s32 n, u32 rgb, u32 a)
{
    VEnt *e = &((Obj *)o)->vt[n];
    u32 r = rgb24(rgb);

    ((void (*)(void *, u32))e->fn)((char *)o + e->delta, r | (a << 24));
}

static inline void destroy(Self *self)
{
    if (self) {
        VEnt *e = &self->vt[21];

        ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
    }
}

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_addeq(V3 *a, V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void v3_mul(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

s32 EffectTeleport_v2(Self *self)
{
    s32 *h = &self->handle;
    s32 count;
    V3 pt;
    V3 v;
    V3 w;
    V3 n;
    V3 t;
    f32 height;
    f32 best;
    s32 i;
    s32 j;

    count = FUN_00180d48(vobj(vobj(handle_target(h), 39), 2));
    if (count <= 0) {
        destroy(self);
        return 0;
    }
    {
        f32 k = (f32)self->t / (f32)self->total;

        self->z = vfloat(handle_target(h), 7) * k;
    }
    /* limite em variavel: com o literal o gcc emite slti 46 em vez de li 45 + slt */
    {
        s32 start = 45;

        if (self->t > start) {
            f32 f = (f32)(self->t - start) / 15.0f;
            u32 c = vuint(vobj(handle_target(h), 39), 10);
            s32 a = (s32)(f * -255.0f + 255.0f);

            vcolor(vobj(handle_target(h), 39), 11, c, a);
        } else {
            u32 c = vuint(vobj(handle_target(h), 39), 10);

            vcolor(vobj(handle_target(h), 39), 11, c, 0xFF);
        }
    }
    best = 999.0f;
    pt = *(V3 *)vobj(handle_target(h), 1);
    for (i = 0; i < 20; i++) {
        s32 frame = (s32)rnd() % count;
        void *a;
        void *b;
        void *d;
        f32 dz;

        v3_set(&v, 0.0f, 0.0f, 0.0f);
        a = vobj(vobj(handle_target(h), 39), 2);
        b = vobj(vobj(vobj(handle_target(h), 36), 8), 11);
        d = vobj(handle_target(h), 3);
        FUN_00180f88(a, b, &D_004D5838, d, frame, &v, &height, 0, 1.0f);
        dz = v.z - self->z;
        dz = fabsf(dz);
        if (dz < best) {
            pt = v;
            best = dz;
        }
    }
    for (j = 0; j < 10; j++) {
        V3 *p = &pt;
        V3 *d = &t;

        randdir(&t);
        { f32 s = invsqrt(t.x * t.x + t.y * t.y + t.z * t.z); v3_scale(d, s); }
        n = *d;
        v3_mul(&w, &n, 2.0f);
        v3_add(&v, p, &w);
        v3_addeq(&v, (V3 *)vobj(handle_target(h), 1));
        particle_add(D_004D5050, &v, &D_004D5838, 0.0f);
    }
    if (++self->t > self->total)
        destroy(self);
    return 1;
}
