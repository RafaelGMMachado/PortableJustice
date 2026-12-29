/* FUN_002c63e8: estado 6 de um chefe elétrico: solta raios entre os ossos e, dos quadros 65 a 139, um feixe à frente
 * com faíscas, luzes e dano em quem está no alvo. No quadro 160 passa ao estado 4. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Boss {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p6[0x4AA];
    s32 state;              /* 0x4B0 */
    s32 f4B4;
    s32 t;                  /* 0x4B8 */
} Boss;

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
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define MODEL(o) VCALL(PFP, VCALL(PFP, o, 0x138), 0x10)
#define ANIM(o) VCALL(PFP, VCALL(PFP, VCALL(PFP, o, 0x120), 0x40), 0x58)

extern s32 D_003FAC0C;
extern char D_006CB720[];

extern u32 FUN_00188c60(void *);
extern s32 FUN_00180d48(void *);
#ifdef __mips__ /* s16 no console estenderia o sinal na chamada */
extern void FUN_00180f88(void *, void *, V3, s32, s32, V3 *, f32 *, void *, f32);
#else
extern void FUN_00180f88(void *, void *, BYREF(V3), s16, s32, V3 *, f32 *, void *, f32);
#endif
#ifdef __mips__ /* s16 no console estenderia o sinal na chamada */
extern void FUN_0017e2c0(void *, V3, s32, void *, s32, V3 *, V3 *, f32);
#else
extern void FUN_0017e2c0(void *, BYREF(V3), s16, void *, s32, V3 *, V3 *, f32);
#endif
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
extern void FUN_00297f10(V3 *, f32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00182890(V3, V3, void **, s32);
#else
extern void FUN_00182890(BYREF(V3), BYREF(V3), void **, s32);
#endif
extern s64 actor_get_flags(void *);
extern s32 FUN_0011dd38(void *, f32, s32, s32, s32, s32, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void v3_splat(V3 *v, f32 k) { v->x = k; v->y = k; v->z = k; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_sub(V3 *v, V3 *o) { v->x -= o->x; v->y -= o->y; v->z -= o->z; }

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
    t->id = FUN_0018eb40(*ta, *tb, size, 0x12C, 8, 0xC87864FF, 0.5f);
#else
    t->id = FUN_0018eb40(BYREF_ARG(*ta), BYREF_ARG(*tb), 0x12C, 8, 0xC87864FF, size, 0.5f);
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

/* cada vetor ocupa 16 bytes; os trechos da função dividem as vagas */
typedef struct V3S { V3 v; s32 pad; } V3S;
typedef struct Frame {
    V3S s[13];
    void *list[12];         /* 0xD0 */
    s64 mask;               /* 0x100 */
} Frame;
#define S(off) (fr.s[(off) >> 4].v)

/* posição do vértice `idx` do modelo na animação atual */
#define VERTEX(idx, out) { \
    void *m_ = MODEL(self); \
    void *k_ = ANIM(self); \
    s32 yaw_; \
    S(0x20) = *POS(self); \
    yaw_ = VCALL(PFI, self, 0x18); \
    FUN_00180f88(m_, k_, BYREF_ARG(S(0x20)), yaw_, idx, out, 0, 0, VCALL(PFF, self, 0x78)); }

/* posição do osso `bone` */
#define BONE(bone, out) { \
    void *m_ = MODEL(self); \
    void *k_; \
    s32 yaw_; \
    S(0x20) = *POS(self); \
    yaw_ = VCALL(PFI, self, 0x18); \
    k_ = ANIM(self); \
    FUN_0017e2c0(m_, BYREF_ARG(S(0x20)), yaw_, k_, bone, out, 0, VCALL(PFF, self, 0x78)); }

void FUN_002c63e8(Boss *self)
{
    Frame fr;
    s32 first;

    if (FUN_00188c60(self) % 100 < 8) {
        s32 n = FUN_00180d48(MODEL(self));
        s32 i1 = (s32)FUN_00188c60(self) % n;
        s32 i2 = (s32)FUN_00188c60(self) % n;

        v3_zero(&S(0x00));
        v3_zero(&S(0x10));
        VERTEX(i1, &S(0x00))
        VERTEX(i2, &S(0x10))
        addBolt(FUN_00296300(), &S(0x00), &S(0x10), 4, 30.0f, &S(0x30), &S(0x40));
    }
    first = 0x41;
    if (self->t >= first && self->t < 0x8C) {
        f32 f;

        v3_zero(&S(0x00));
        v3_zero(&S(0x10));
        BONE(1, &S(0x00))
        BONE(0, &S(0x10))
        {
            f32 c = FUN_00142c98(self->yaw);
            f32 s = FUN_00142d50(self->yaw);

            v3_set(&S(0x50), c, s, 0.0f);
        }
        v3_set(&S(0x30), S(0x50).x * 100.0f, S(0x50).y * 100.0f, S(0x50).z);
        v3_set(&S(0x20), S(0x00).x + S(0x30).x, S(0x00).y + S(0x30).y, S(0x30).z);
        if (self->t == first) {
            s32 i, ang;

            S(0x30) = S(0x20);
            S(0x30).z += 10.0f;
            for (i = 0, ang = 0; i < 25; i++, ang += 0x10000 / 25) {
                f32 c = FUN_00142c98(ang);
                f32 s = FUN_00142d50(ang);

                v3_set(&S(0x40), c, s, 0.0f);
                v3_set(&S(0x60), S(0x40).x * 50.0f, S(0x40).y * 50.0f, S(0x40).z);
                particle_add(D_006CB720, &S(0x30), &S(0x60), 0.0f);
            }
        }
        v3_dif(&S(0x30), &S(0x20), &S(0x00));
        for (f = 0.0f; f < 1.0f; f += 0.2f) {
            v3_mul(&S(0x70), &S(0x30), f);
            v3_sum(&S(0x40), &S(0x00), &S(0x70));
#ifdef __mips__
            face_sprite_add(S(0x40), 5.0f, 30000.0f, 100, 100, 200, 128, D_003FAC0C, 0, 2);
#else
            face_sprite_add(BYREF_ARG(S(0x40)), 5.0f, 30000.0f, 100, 100, 200, 128, D_003FAC0C, 0, 2);
#endif
        }
        FUN_00188d68(&S(0x80), self);
        v3_mul(&S(0x50), &S(0x80), 2.5f);
        v3_sum(&S(0x40), &S(0x00), &S(0x50));
        FUN_00188d68(&S(0x90), self);
        v3_mul(&S(0x60), &S(0x90), 50.0f);
        v3_sum(&S(0x50), &S(0x20), &S(0x60));
        S(0x40).z = S(0x00).z;
        S(0x50).z = 0.0f;
        addBolt(FUN_00296300(), &S(0x40), &S(0x50), 4, 40.0f, &S(0x60), &S(0x70));
        FUN_00297f10(&S(0x50), 4.0f);
        if (FUN_00188c60(self) % 100 < 10) {
            s32 i;

            v3_zero(&S(0x60));
            v3_zero(&S(0x70));
            S(0x60) = S(0x70) = S(0x20);
            v3_splat(&S(0xB0), 1.0f);
            v3_mul(&S(0xA0), &S(0xB0), 50.0f);
            v3_sub(&S(0x60), &S(0xA0));
            v3_splat(&S(0xC0), 1.0f);
            v3_mul(&S(0xA0), &S(0xC0), 50.0f);
            v3_add(&S(0x70), &S(0xA0));
            fr.mask = 0x40820200;
            FUN_00181bb8(&fr.mask);
#ifdef __mips__
            FUN_00182890(S(0x60), S(0x70), fr.list, 12);
#else
            FUN_00182890(BYREF_ARG(S(0x60)), BYREF_ARG(S(0x70)), fr.list, 12);
#endif
            FUN_00181bd0();
            for (i = 0; fr.list[i]; i++) {
                void *o = fr.list[i];

                if (o && (actor_get_flags(o) & ((s64)0x8000 << 20)))
                    FUN_0011dd38(o, 2.5f, 60, 0, 255, 100, 120);
            }
        }
    }
    if (self->t >= 0xA0)
        self->state = 4;
}
