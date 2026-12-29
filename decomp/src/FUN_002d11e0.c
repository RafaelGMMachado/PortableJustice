/* FUN_002d11e0: ataque de chefe: uma onda de choque cresce em anel e empurra os jogadores, enquanto raios saem
 * das duas mãos até o chão. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* No jogo os ponteiros têm 32 bits; os comentários são os deslocamentos originais. */
typedef struct Boss {
    char *vt;               /* 0x000 */
    char p4[0x490];
    void *f494;             /* 0x494 */
    char p498[0x78];
    s32 phase;              /* 0x510 */
    s32 t;                  /* 0x514 */
} Boss;

typedef struct Player {     /* 0xB8 */
    char p0[0x6C];
    void *obj;              /* 0x6C */
    char p70[0x48];
} Player;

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
static inline void *vget(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define MODEL(o) vget(vget(o, 0x138), 0x10)
#define ANIM(o) vget(vget(vget(o, 0x120), 0x40), 0x58)

asm(".extern D_003F9AD8, 4"); /* acesso por $gp */
asm(".extern D_003F9AD4, 4");
asm(".extern D_003F9AE8, 4");
asm(".extern D_003FBBC0, 4");
extern char *D_003F9AD4;
extern char *D_003F9AD8;
extern f32 D_003F9AE8;      /* raio da onda */
extern s32 D_003FBBC0[2];   /* jogador já atingido */
extern char D_003E72F8[];
extern char D_006CBD08[];
extern Player D_006C2D60[];
extern V3 D_004D5838;

extern void FUN_002cb4d0(void *);
extern void FUN_002cae10(void *, char *);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern f32 FUN_002ca018(void *, u32);
extern s32 lib_fixunssfsi(f32);
/* No EE inteiros e floats vÃ£o em registradores separados, e o original carrega os dois ponteiros antes dos floats (a
 * assinatura real deve ser (alvo, autor, min, max, ...)). Fora do EE a ordem tem de ser a da definiÃ§Ã£o no repositÃ³rio. */
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#define HIT(o, by, lo, hi, fl, dir) FUN_00163408(o, by, lo, hi, fl, 0, 0, 0, dir)
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#define HIT(o, by, lo, hi, fl, dir) FUN_00163408(lo, hi, o, by, fl, 0, 0, 0, dir)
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
extern void FUN_002a8560(void *, s32);
extern s32 FUN_002cb490(void *);
extern s32 FUN_002d4110(void *);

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
    t->id = FUN_0018eb40(*ta, *tb, size, 0xC8, 8, 0xC87864FF, 0.5f);
#else
    t->id = FUN_0018eb40(BYREF_ARG(*ta), BYREF_ARG(*tb), 0xC8, 8, 0xC87864FF, size, 0.5f);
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
typedef struct Frame { V3S s[8]; } Frame;
#define S(off) (fr.s[(off) >> 4].v)

/* posição do osso `bone` */
#define BONE(bone, out) { \
    void *m_ = MODEL(self); \
    void *k_; \
    s32 yaw_; \
    S(0x20) = *POS(self); \
    yaw_ = vint(self, 0x18); \
    k_ = ANIM(self); \
    FUN_0017e2c0(m_, BYREF_ARG(S(0x20)), yaw_, k_, bone, out, 0, vflt(self, 0x78)); }

void FUN_002d11e0(Boss *self)
{
    Frame fr;
    s32 i;
    s32 j;
    s32 start;
    s32 end;

    if (self->t == 1) {
        FUN_002cb4d0(self);
        FUN_002cae10(self, D_003E72F8);
        D_003FBBC0[1] = 0;
        D_003FBBC0[0] = 0;
        D_003F9AE8 = 0.0f;
    }
    if (self->t == 0x19)
        FUN_001a43f8(lump_get_entry(D_003F9AD8, D_003F9AD4, 1), self, 1.0f);
    if (self->t >= 0x3C && D_003F9AE8 < 200.0f) {
        D_003F9AE8 += 7.5f;
        S(0x00) = *POS(self);
        S(0x00).z += 10.0f;
        for (i = 0; i < 100; i++) {
            u16 ang = FUN_00188c60(self) % 0xFFFE;
            f32 s = FUN_00142c98(ang);
            f32 c = FUN_00142d50(ang);

            v3_set(&S(0x10), s, c, 0.0f);
            v3_mul(&S(0x30), &S(0x10), D_003F9AE8);
            v3_sum(&S(0x20), &S(0x00), &S(0x30));
            S(0x10) = S(0x20);
            particle_add(D_006CBD08, &S(0x10), &D_004D5838, 0.0f);
        }
        for (j = 0; j < 2; j++) {
            if (D_003F9AE8 >= FUN_002ca018(self, j) && !D_003FBBC0[j]) {
                v3_dif(&S(0x20), POS(D_006C2D60[j].obj), &S(0x00));
                v3_norm(&S(0x10), &S(0x20));
                v3_scale(&S(0x10), 200.0f);
                HIT(D_006C2D60[j].obj, self, 25.0f, 25.0f, 0x10000000, &S(0x10));
                D_003FBBC0[j] = 1;
            }
        }
    }
    start = 0x23;
    end = 0x6E;
    if (self->t > start && self->t < end) {
        v3_zero(&S(0x00));
        v3_zero(&S(0x10));
        BONE(1, &S(0x10))
        BONE(0, &S(0x00))
        v3_set(&S(0x40), 0.0f, 0.0f, 50.0f);
        v3_dif(&S(0x20), &S(0x00), &S(0x40));
        v3_set(&S(0x50), 0.0f, 0.0f, 50.0f);
        v3_dif(&S(0x40), &S(0x10), &S(0x50));
        if (FUN_00188c60(self) % 100 < 50) {
            addBolt(FUN_00296300(), &S(0x00), &S(0x20), 1, 30.0f, &S(0x60), &S(0x70));
            addBolt(FUN_00296300(), &S(0x10), &S(0x40), 1, 30.0f, &S(0x50), &S(0x60));
        }
        if (self->t == 0x50)
            FUN_002a8560(self->f494, 0);
    } else if (self->t > end) {
        if (FUN_002cb490(self) && self->phase < 4)
            FUN_002d4110(self);
    }
}
