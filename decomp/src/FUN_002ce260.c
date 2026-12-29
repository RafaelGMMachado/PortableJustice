/* FUN_002ce260: um ataque de chefe: no quadro 1 cria o efeito de aviso, depois solta faíscas e raios na mão, dispara
 * na direção do alvo e encerra no quadro 110. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Boss {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p6[0x4FE];
    s32 state;              /* 0x504 */
    s32 prevState;          /* 0x508 */
    char p50C[8];
    s32 t;                  /* 0x514 */
    char p518[4];
    s32 nMax;               /* 0x51C */
    s32 n;                  /* 0x520 */
    char p524[0x30];
    s32 f554;               /* 0x554 */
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

extern s32 D_003F736C;
extern char *D_003F9ACC;
extern char *D_003F9AD8;
asm(".extern D_003F9AD8, 4"); /* acesso por $gp fora de delay slot */
extern char D_003E7298[], D_003E72B0[];
extern char D_006CB890[];
extern V3 D_004D5838;

extern void FUN_002cb4d0(void *);
extern void FUN_002ca978(void *, s32);
extern void FUN_002cae10(void *, char *);
extern void FUN_002cac98(void *);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern void *LightEffect_construct(void *, V3 *, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, f32, f32, f32);
#else
extern void *LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
#endif
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
#ifdef __mips__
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
extern void FUN_00188d68(V3 *, void *);
extern s32 lib_fixunssfsi(f32);
extern void *FUN_002ca6c8(void *);
extern void *FUN_00294700(void);
extern void *FUN_00294ec8(void *, void *, V3 *, V3 *, s32, char *);
extern void FUN_002cdc00(void *, s32);
extern void FUN_002d0d88(void *, s32);
extern void FUN_002ce218(void *, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

/* Normaliza com 1/sqrt(x) aproximado, pelos bits do float. */
static inline void v3_norm(V3 *out, V3 *v)
{
    f32 sum = v->x * v->x + v->y * v->y + v->z * v->z;
    u32 bits = *(u32 *)&sum;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);
    f32 s = *(f32 *)&k;

    v3_scale(v, s);
    *out = *v;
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
    t->id = FUN_0018eb40(*ta, *tb, size, 0x64, 8, 0xC87864FF, 0.5f);
#else
    t->id = FUN_0018eb40(BYREF_ARG(*ta), BYREF_ARG(*tb), 0x64, 8, 0xC87864FF, size, 0.5f);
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
typedef struct Frame { V3S s[7]; } Frame;
#define S(off) (fr.s[(off) >> 4].v)

/* posição do osso `bone` */
#define BONE(bone, out) { \
    void *m_ = MODEL(self); \
    void *k_; \
    s32 yaw_; \
    S(0x10) = *POS(self); \
    yaw_ = VCALL(PFI, self, 0x18); \
    k_ = ANIM(self); \
    FUN_0017e2c0(m_, BYREF_ARG(S(0x10)), yaw_, k_, bone, out, 0, VCALL(PFF, self, 0x78)); }

void FUN_002ce260(Boss *self)
{
    Frame fr;
    s32 fire;
    s32 end;

    if (self->t == 1) {
        FUN_002cb4d0(self);
        FUN_002ca978(self, 3);
        FUN_002cae10(self, D_003E7298);
        FUN_002cac98(self);
        self->n++;
        S(0x00) = *POS(self);
        S(0x00).z += 10.0f;
#ifdef __mips__
        LightEffect_construct(FUN_0017b380(0xC8), &S(0x00), 140.0f, 140.0f, 200.0f, 0.0f, 140.0f, 140.0f, 200.0f, 0.0f, 0, 0,
                     72.0f, 12.0f, 1.0f, 1.9f);
#else
        LightEffect_construct(FUN_0017b380(0xC8), &S(0x00), 0, 0, 140.0f, 140.0f, 200.0f, 0.0f, 140.0f, 140.0f, 200.0f, 0.0f, 72.0f, 12.0f, 1.0f, 1.9f);
#endif
        FUN_001a43f8(lump_get_entry(D_003F9AD8, D_003F9ACC, 1), self, 1.0f);
    }
    fire = self->f554 ? 0x53 : 0x50;
    end = 0x6E;
    if (self->t < fire) {
        s32 bone = 1;
        s32 i;

        if (self->f554)
            bone = 0;
        v3_zero(&S(0x00));
        BONE(bone, &S(0x00))
        for (i = 0; i < 5; i++) {
            FUN_00188d68(&S(0x30), self);
            v3_mul(&S(0x20), &S(0x30), 10.0f);
            v3_sum(&S(0x10), &S(0x00), &S(0x20));
            particle_add(D_006CB890, &S(0x10), &D_004D5838, 0.0f);
        }
        if (!(D_003F736C & 1))
            addBolt(FUN_00296300(), &S(0x00), &S(0x00), 7, 20.0f, &S(0x10), &S(0x20));
    } else if (self->t == fire) {
        s32 bone;
        void *o;

        if (self->f554)
            bone = 0;
        else
            bone = 1;
        v3_zero(&S(0x00));
        {
            void *m = MODEL(self);
            V3 *pos = &D_004D5838;
            s32 yaw = VCALL(PFI, self, 0x18);
            void *k = ANIM(self);

            FUN_0017e2c0(m, BYREF_ARG(*pos), yaw, k, bone, &S(0x00), 0, VCALL(PFF, self, 0x78));
        }
        v3_sum(&S(0x10), POS(self), &S(0x00));
        {
            f32 c = FUN_00142c98(self->yaw);
            f32 s = FUN_00142d50(self->yaw);

            v3_set(&S(0x20), c, s, 0.0f);
        }
        o = FUN_002ca6c8(self);
        if (o) {
            S(0x40) = *POS(o);
            S(0x40).z += VCALL(PFF, o, 0x38) * 0.5f;
            v3_dif(&S(0x60), &S(0x40), &S(0x10));
            v3_norm(&S(0x50), &S(0x60));
            S(0x20) = S(0x50);
        }
        FUN_00294ec8(FUN_00294700(), self, &S(0x10), &S(0x20), 0xE, D_003E72B0);
    } else if (self->t < 0x6E) {
        if (D_003F736C % 5 == 0) {
            s32 bone;

            if (self->f554)
                bone = 0;
            else
                bone = 1;
            v3_zero(&S(0x00));
            BONE(bone, &S(0x00))
            addBolt(FUN_00296300(), &S(0x00), &S(0x00), 7, 15.0f, &S(0x10), &S(0x20));
        }
    } else if (self->t == end) {
        if (self->n == self->nMax) {
            if (self->f554) {
                self->prevState = self->state;
                self->state = 1;
                self->t = 0;
            } else if (self->prevState == 1) {
                FUN_002cdc00(self, 0);
            } else {
                FUN_002d0d88(self, 1);
            }
            self->n = 0;
        } else {
            FUN_002ce218(self, 4);
        }
    }
}
