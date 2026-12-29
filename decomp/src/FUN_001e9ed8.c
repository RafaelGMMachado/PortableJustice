#include "../include/function_names.h"
asm(".extern D_003FB2C8, 4");
asm(".extern D_003FB2CC, 4");
asm(".extern D_003FB2D0, 4");
#include "../include/common.h"

/* Power::EffectGLDome::Draw: faiscas da redoma, dos impactos e do anel onde ela corta o chao. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define POS(o) VC(V3 *, o, 0x8)
#define DESTROY(self) \
    if (self) { \
        VE *e = (VE *)((self)->vt + 0xA8); \
        ((void (*)(void *, s32))e->f)((char *)(self) + e->d, 3); \
    }

extern void *handle_target(H *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }

typedef struct Sub { s32 on; s32 id; char mat[0x30]; } Sub;
typedef struct Spot { s32 id; V3 pos; } Spot;
typedef struct Dome {
    s32 f0;
    H h;            /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    f32 fC;         /* 0x0C */
    Sub sub;        /* 0x10 */
    s32 nspot;      /* 0x48 */
    Spot spot[20];  /* 0x4C */
    f32 size;       /* 0x18C */
    f32 power;      /* 0x190 */
    s32 total;      /* 0x194 */
    s32 time;       /* 0x198 */
    s32 snd;        /* 0x19C */
    H shield;       /* 0x1A0 */
} Dome;

extern s32 D_003FB2C8;
extern s32 D_003FB2CC;
extern s32 D_003FB2D0;
extern u32 D_003F7278;
extern char D_006C3778[];
extern char D_006C37D0[];
extern char D_006C3828[];
extern char D_006C3DA8[];
extern V3 D_004D5838;
extern f32 FUN_001e96e8(Dome *);
extern void *FUN_0018b780(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 sqrtf(f32);      /* FUN_0036e610; o nome certo faz o compilador embutir sqrt.s */

static inline void v3_mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt_(f32 x)
{
    union { f32 f; u32 i; } u;

    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}
static inline u32 rnd(void) { D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F; return D_003F7278 >> 16; }
static inline f32 frnd(void) { return (f32)(s32)rnd() * (1.0f / 65536.0f); }
static inline f32 rnd1(void) { return frnd() * 2.0f - 1.0f; }

#define SCALE(r, a, k) { f32 x_ = (a).x * (k), y_ = (a).y * (k), z_ = (a).z * (k); (r).x = x_; (r).y = y_; (r).z = z_; }
#define LEN2(v) ((v).x * (v).x + (v).y * (v).y + (v).z * (v).z)
/* ponto ao acaso dentro da esfera de raio 1 */
#define IN_SPHERE(v) \
    v3_set(&v, 0.0f, 0.0f, 0.0f); \
    do { \
        v3_set(&v, rnd1(), rnd1(), rnd1()); \
    } while (LEN2(v) > 1.0f)
#define SHELL(n, tmp, emit) \
    for (i = (n) - 1; i >= 0; i--) { \
        IN_SPHERE(tmp); \
        dir = tmp; \
        v3_mul(&dir, rsqrt_(LEN2(dir))); \
        d = dir; \
        SCALE(v, d, r) \
        FUN_0018b7e0(emit, &v, &D_004D5838, 0.0f); \
    }

void FUN_001e9ed8(Dome *self, V3 *pos)
{
    V3 v;           /* 0x30 */
    V3 d;           /* 0x40 */
    V3 dir;         /* 0x50 */
    V3 t1;          /* 0x60 */
    V3 t2;          /* 0x70 */
    V3 t3;          /* 0x80 */
    V3 t4;          /* 0x90 */
    V3 t5;          /* 0xA0 */
    char *o = handle_target(&self->h);
    f32 r, h;
    s32 i;

    if (!D_003FB2C8) {
        FUN_0018b780(D_006C3778, 0x2F, 0xB7, 0x19, 0xBD, 0x43, 0x7E, 0x40, 4.0f, 4.0f, 0.0f, 0, 0, 1, 9, 0);
        D_003FB2C8 = 1;
    }
    if (!D_003FB2CC) {
        FUN_0018b780(D_006C37D0, 0x2F, 0xB7, 0x80, 0xBD, 0x43, 0x7E, 0xB7, 28.0f, 28.0f, 0.0f, 0, 0, 1, 9, 0);
        D_003FB2CC = 1;
    }
    if (!D_003FB2D0) {
        FUN_0018b780(D_006C3828, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 4.0f, 4.0f, 0.0f, 0xFF, 0, 1, 9, 0);
        D_003FB2D0 = 1;
    }
    r = FUN_001e96e8(self) * self->size;
    SHELL(200, t1, D_006C3DA8)
    if (self->fC > 0.0f) {
        SHELL(300, t2, D_006C3778)
        self->fC -= 1.0f / 60.0f;
    }
    SHELL(150, t1, D_006C3778)
    {
        s32 k;

        for (k = 0; k < 20; k++) {
            Spot *sp = &self->spot[k];
            s32 j;

            if (sp->id >= 0) {
                sp->id--;
                d = sp->pos;
                SCALE(v, d, r)
                for (j = 19; j >= 0; j--) {
                    V3 *from = &v;

                    IN_SPHERE(t5);
                    t4 = t5;
                    SCALE(t3, t4, 10.0f)
                    v3_add(&t1, from, &t3);
                    v3_mul(&t1, rsqrt_(LEN2(t1)));
                    dir = t1;
                    SCALE(d, dir, r)
                    particle_add(D_006C37D0, &d, &D_004D5838, 0.0f);
                }
            }
        }
    }
    h = pos->z - VC(f32, VC(void *, o, 0x138), 0x80);
    if (__builtin_fabsf(h) < r) {
        f32 ring = sqrtf(r * r - h * h);
        s32 a;

        for (a = (u16)(rnd() % 2000); a < 0xFFFE; a += 2000) {
            v3_set(&v, ring * FUN_00142c98(a), ring * FUN_00142d50(a), 0.0f);
            v.z = -h;
            particle_add(D_006C3828, &v, &D_004D5838, 0.0f);
        }
    }
}
