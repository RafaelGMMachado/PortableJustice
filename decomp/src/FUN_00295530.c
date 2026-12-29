/* FUN_00295530: quadro de um efeito, por tipo: esfera de 35 partículas que cresce (com raios ou espalhando), luzes que
 * duram 12 quadros, anel que cresce até matar o objeto, círculo de partículas e luz que apaga. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

__asm__(".extern D_003FBA68, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Fx {
    char *vt;               /* 0x00 */
    char p4[0x54];
    s32 kind;               /* 0x58 */
    s32 t;                  /* 0x5C */
    f32 size;               /* 0x60 */
} Fx;

/* Raio entre dois pontos. */
typedef struct Bolt {       /* 0x24 */
    s32 id;
    V3 a;
    V3 b;
    s32 life;
    void *h;
} Bolt;

typedef struct FxMgr {
    char p0[0x5C];
    s32 nBolt;              /* 0x5C */
    char p60[0x194];
    Bolt *bolt[60];         /* 0x1F4 */
} FxMgr;

typedef void *(*PFP)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))

extern s32 D_003FBA68;
extern V3 D_006C7B68[35];
extern V3 D_004D5838;
extern u32 D_003F7278;
extern s32 D_003F736C;
extern s32 D_003FAC0C;
extern s32 D_003FAA5C;
extern char D_006CA1D8[], D_006CA230[], D_006CA2E0[], D_006CA338[];

extern void FUN_00182110(void *);
extern FxMgr *FUN_00296300(void);
#ifdef __mips__ /* operator new: o gcc 2.95 marca o retorno como sem alias só pelo nome */
extern void *__builtin_new(s32) __asm__("FUN_0017c778");
#else
extern void *FUN_0017c778(s32);
#define __builtin_new FUN_0017c778
#endif
extern void handle_set(void *, void *);
extern void *handle_target(void *);
#ifdef __mips__
extern s32 FUN_0018eb40(V3, V3, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(BYREF(V3), BYREF(V3), s32, s32, u32, f32, f32);
#endif
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, V3 *, f32);
#ifdef __mips__
extern void face_sprite_add(V3, f32, f32, s32, s32, s32, s32, s32, s16, s32);
#else
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
#endif
extern void FUN_00188d68(V3 *, void *);
extern s32 lib_fixunssfsi(f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 rndf(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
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

static inline Bolt *newBolt(V3 *a, V3 *b, s32 life, f32 size, V3 *ta, V3 *tb)
{
    Bolt *t = __builtin_new(sizeof(Bolt));
    void *h;

    v3_zero(&t->a);
    v3_zero(&t->b);
    t->h = 0;
    handle_set(&t->h, 0);
    t->a = *a;
    t->b = *b;
    t->life = life;
    handle_set(&t->h, 0);
    h = t->h;
    *ta = *a;
    *tb = *b;
    if (h) {
        v3_add(ta, POS(handle_target(&t->h)));
        v3_add(tb, POS(handle_target(&t->h)));
    }
#ifdef __mips__
    t->id = FUN_0018eb40(*ta, *tb, size, 0x96, 8, 0xC87864FF, 0.5f);
#else
    t->id = FUN_0018eb40(BYREF_ARG(*ta), BYREF_ARG(*tb), 0x96, 8, 0xC87864FF, size, 0.5f);
#endif
    return t;
}

static inline void addBolt(FxMgr *m, V3 *a, V3 *b, s32 life, f32 size, V3 *ta, V3 *tb)
{
    s32 i;

    for (i = 0; i < 60; i++) {
        if (!m->bolt[i]) {
            m->bolt[i] = newBolt(a, b, life, size, ta, tb);
            m->nBolt++;
            break;
        }
    }
}

/* mata o objeto depois de `life` quadros */
static inline void expire(Fx *self, s32 life)
{
    if (self->t > life)
        FUN_00182110(self);
}

/* cada vetor ocupa 16 bytes; os trechos da função dividem as vagas */
typedef struct V3S { V3 v; s32 pad; } V3S;
typedef struct Frame { V3S s[7]; } Frame;
#define S(off) (fr.s[(off) >> 4].v)

void dirty_ParticleEffect_v23(Fx *self)
{
    Frame fr;

    self->t++;
    if (self->kind == 0 || self->kind == 1) {
        if (!D_003FBA68) {
            V3 *p = D_006C7B68;
            s32 n;

            for (n = 34; n != -1; n--, p++)
                v3_zero(p);
            D_003FBA68 = 1;
        }
        if (self->t == 1) {
            s32 i;

            for (i = 0; i < 35; i++) {
                V3 *d = &D_006C7B68[i];

                FUN_00188d68(&S(0x00), self);
                *d = S(0x00);
            }
        }
        if (self->kind == 0) {
            s32 i;

            for (i = 0; i < 35; i++) {
                V3 *p = POS(self);

                v3_mul(&S(0x10), &D_006C7B68[i], self->size);
                v3_sum(&S(0x00), p, &S(0x10));
                particle_add(D_006CA1D8, &S(0x00), &D_004D5838, 0.0f);
                D_006C7B68[i].z -= 1.0f / 60.0f;
            }
            if (D_003F736C % 20 == 0) {
                V3 *p = POS(self);
                FxMgr *m;

                FUN_00188d68(&S(0x30), self);
                v3_mul(&S(0x20), &S(0x30), 35.0f);
                v3_sum(&S(0x00), p, &S(0x20));
                m = FUN_00296300();
                addBolt(m, &S(0x00), POS(self), 5, 20.0f, &S(0x40), &S(0x50));
            }
            self->size += 5.25f;
        } else if (self->kind == 1) {
            s32 i;

            for (i = 0; i < 35; i++) {
                V3 *p = POS(self);

                v3_mul(&S(0x20), &D_006C7B68[i], self->size);
                v3_sum(&S(0x10), p, &S(0x20));
                S(0x60).x = 2.0f * rndf() - 1.0f;
                S(0x60).y = 2.0f * rndf() - 1.0f;
                S(0x60).z = 2.0f * rndf() - 1.0f;
                S(0x40) = *v3_normalize(&S(0x60));
                v3_mul(&S(0x30), &S(0x40), 2.0f);
                v3_sum(&S(0x00), &S(0x10), &S(0x30));
                particle_add(D_006CA230, &S(0x00), &D_004D5838, 0.0f);
                D_006C7B68[i].z -= 1.0f / 60.0f;
            }
            self->size += 8.25f;
        }
        expire(self, 60);
    } else if (self->kind == 3) {
        S(0x00) = *POS(self);
#ifdef __mips__
        face_sprite_add(S(0x00), 10.0f, 42000.0f, 64, 128, 200, 50, D_003FAC0C, 0, 0);
#else
        face_sprite_add(BYREF_ARG(S(0x00)), 10.0f, 42000.0f, 64, 128, 200, 50, D_003FAC0C, 0, 0);
#endif
        expire(self, 12);
    } else if (self->kind == 2) {
        S(0x00) = *POS(self);
#ifdef __mips__
        face_sprite_add(S(0x00), 10.0f, 42000.0f, 200, 200, 0, 50, D_003FAC0C, 0, 0);
#else
        face_sprite_add(BYREF_ARG(S(0x00)), 10.0f, 42000.0f, 200, 200, 0, 50, D_003FAC0C, 0, 0);
#endif
        expire(self, 12);
    } else if (self->kind == 4) {
        S(0x00) = *POS(self);
#ifdef __mips__
        face_sprite_add(S(0x00), 10.0f, 20000.0f, 200, 128, 64, 50, D_003FAC0C, 0, 0);
#else
        face_sprite_add(BYREF_ARG(S(0x00)), 10.0f, 20000.0f, 200, 128, 64, 50, D_003FAC0C, 0, 0);
#endif
        expire(self, 12);
    } else if (self->kind == 5) {
        s32 i, ang;

        self->size += 3.0f;
        if (self->size >= 125.0f)
            FUN_00182110(self);
        for (ang = 0, i = 0; i < 30; i++, ang += 0x10000 / 30) {
            f32 c = FUN_00142c98(ang);
            f32 s = FUN_00142d50(ang);
            V3 *p;
            s32 j;

            v3_set(&S(0x00), c, s, 0.0f);
            p = POS(self);
            v3_mul(&S(0x20), &S(0x00), self->size);
            v3_sum(&S(0x10), p, &S(0x20));
            S(0x20) = D_004D5838;
            for (j = 0; j < 2; j++)
                particle_add(D_006CA338, &S(0x10), &S(0x20), 0.0f);
        }
    } else if (self->kind == 6) {
        s32 ang;

        for (ang = 2000; ang < 0xFFFE; ang += 0xFFF) {
            f32 c = FUN_00142c98(ang);
            f32 s = FUN_00142d50(ang);
            V3 *p;

            v3_set(&S(0x00), c, s, 0.0f);
            p = POS(self);
            v3_mul(&S(0x20), &S(0x00), 28.0f);
            v3_sum(&S(0x10), p, &S(0x20));
            S(0x10).z = 5.0f;
            particle_add(D_006CA2E0, &S(0x10), &D_004D5838, 0.0f);
        }
        expire(self, 60);
    } else if (self->kind == 7) {
        s32 a = (f32)self->t / 15.0f * -128.0f + 128.0f;

        S(0x00) = *POS(self);
#ifdef __mips__
        face_sprite_add(S(0x00), 30.0f, 35000.0f, 176, 120, 76, a, D_003FAA5C, 0, 0);
#else
        face_sprite_add(BYREF_ARG(S(0x00)), 30.0f, 35000.0f, 176, 120, 76, a, D_003FAA5C, 0, 0);
#endif
        expire(self, 19);
    }
}
