/* FUN_00131810: fase de explosao de um objeto preso a um alvo (nomes sao hipoteses).
 * Antes de armar, ha 5% de chance por chamada de soltar 1 ou 2 faiscas a partir do
 * alvo e o objeto se destroi; armado, a cada tempo da tabela aplica um efeito no alvo. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Target { VE *vt; char p4[0x68]; s32 f6C; char p70[0x714]; s32 f784; } Target;
typedef struct Handle { s32 h; } Handle;
typedef struct Self {
    s32 f0;
    Handle target;
    VE *vt;
    u32 armed : 1;
    u32 idx : 3;
    s32 times[8];
} Self;

extern u32 D_003F7278;
extern s32 D_003F736C;
extern char D_003CAFA0[];
extern char D_003CAFB0[];
extern char D_003F7218[];
extern char D_003F7220[];

extern Target *handle_target(Handle *h);
extern f32 FUN_00142c98(void *p);
extern f32 FUN_00142d50(void *p);
extern s32 lib_fixunssfsi(f32);
extern void FUN_001f7940(V3 *pos, V3 *dir, f32 k, void *a, void *b, void *c, void *d, s32 e, s32 f);

#define VENT(o, n) (&((Obj *)(o))->vt[n])

static inline void *vget(void *o, s32 n) {
    VE *e = VENT(o, n);
    return ((void *(*)(void *))e->f)((char *)o + e->d);
}

static inline f32 vflt(void *o, s32 n) {
    VE *e = VENT(o, n);
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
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
    do {
        out->x = 2.0f * frand() - 1.0f;
        out->y = 2.0f * frand() - 1.0f;
        out->z = 2.0f * frand() - 1.0f;
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

static inline void randvec(V3 *out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    randdir(out);
}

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

static inline V3 *v3_norm(V3 *v) {
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    return v;
}

static inline V3 v3_normv(V3 *v) {
    v3_norm(v);
    return *v;
}

static inline void v3_mul(V3 *out, V3 *a, f32 k) {
    v3set(out, a->x * k, a->y * k, a->z * k);
}

static inline void addto(V3 *v, V3 *a) { v3set(v, v->x + a->x, v->y + a->y, v->z + a->z); }
static inline void v3_add(V3 *v, V3 *a) {
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static inline f32 fabs_a(f32 x) {
#ifdef __mips__
    f32 r = x;
    __asm__("abs.s %0,%0" : "=f"(r) : "0"(r));
    return r;
#else
    return __builtin_fabsf(x);
#endif
}

s32 EffectBatmanBlock_v2(Self *self) {
    Target *target = handle_target(&self->target);

    if (!self->armed || (target->f784 ^ 0xF) != 0) {
        void *o;

        target->f6C = 0;
        o = vget(target, 39);
        {
            VE *e = VENT(o, 9);
            ((void (*)(void *, s32))e->f)((char *)o + e->d, 0);
        }
        if ((s32)(rnd() % 100) < 5) {
            s32 i;
            s32 n_;

            if ((n_ = (rnd() & 1) + 1) != 0)
            for (i = n_; i != 0; i--) {
                V3 dir;
                V3 pos;
                V3 n;
                V3 t;
                f32 x, y;

                x = FUN_00142c98(vget(handle_target(&self->target), 3));
                y = FUN_00142d50(vget(handle_target(&self->target), 3));
                v3set(&dir, x, y, 0.0f);
                randvec(&t);
                n = t;
                v3_mul(&pos, &n, 1.2f);
                v3_add(&dir, &pos);
                dir.z = fabs_a(dir.z);
                pos = v3_normv(&dir);
                v3_scale(&dir, 3.5f);
                pos = *(V3 *)vget(handle_target(&self->target), 1);
                pos.z += vflt(handle_target(&self->target), 7) * 0.5f;
                FUN_001f7940(&pos, &dir, 1.0f, D_003CAFA0, D_003F7218, D_003CAFB0, D_003F7220, 0, 0);
            }
        }
        if (self) {
            VE *e = &self->vt[21];
            ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
        }
        return 0;
    }
    if (D_003F736C >= self->times[self->idx] - 1) {
        void *o = vget(target, 39);
        VE *e = VENT(o, 9);
        ((void (*)(void *, s32))e->f)((char *)o + e->d, 1 << (self->idx + 2));
        self->idx++;
    }
    return 1;
}
