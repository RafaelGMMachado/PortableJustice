/* FUN_002f0150: ataque giratório de um chefe: o raio cresce, duas pontas opostas soltam partículas e empurram ou ferem
 * os jogadores ao alcance; no fim escolhe o próximo estado. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* No jogo os ponteiros têm 32 bits; os comentários são os deslocamentos originais. */
typedef struct State { char p0[0xC]; char *vt; } State;
typedef struct Self {
    char *vt;               /* 0x000 */
    char p4[0x48C];
    s32 t;                  /* 0x490 */
    char p494[0x20];
    f32 radius;             /* 0x4B4 */
    s32 ang;                /* 0x4B8 */
    char p4BC[0x5C];
    void *target;           /* 0x518 */
} Self;
typedef struct Hero {
    char *vt;               /* 0x000 */
    char p4[0x728];
    State *states[0x16];    /* 0x72C */
    s32 state;              /* 0x784 */
    s32 f788;
    s32 next;               /* 0x78C */
} Hero;
typedef struct Player {     /* 0xB8 */
    char p0[0x6C];
    Hero *obj;              /* 0x6C */
    char p70[0x48];
} Player;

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

asm(".extern D_003F9C10, 4"); /* acesso por $gp */
extern s32 D_003F9C10[2];   /* jogador já atingido nesta volta */
extern struct { s32 n; } D_003F7EA8;
extern struct { u32 seed; } D_003F7278;
extern char D_006CC860[], D_006CC7B0[];
extern V3 D_004D5838;
extern Player D_006C2D60[];

extern void FUN_002f19f8(void *);
extern void FUN_002f1528(void *, s32);
extern void FUN_0018b530(char *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
#ifdef __mips__ /* s16 no console estenderia o sinal na chamada */
extern void FUN_0017e2c0(void *, V3, s32, void *, s32, V3 *, V3 *, f32);
#else
extern void FUN_0017e2c0(void *, BYREF(V3), s16, void *, s32, V3 *, V3 *, f32);
#endif
extern void particle_add(void *, V3 *, V3 *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
extern s64 actor_get_flags(void *);
extern f32 FUN_002ca018(void *, u32);
extern void FUN_00128150(void *, s32, V3 *, s32, s32, s32);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);

static inline s32 irand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }

/* cada vetor ocupa 16 bytes; os trechos da função dividem as vagas */
typedef struct V3S { V3 v; s32 pad; } V3S;
typedef struct Frame { V3S s[7]; } Frame;
#define S(off) (fr.s[((off) - 0x30) >> 4].v)

/* pede a troca de estado, se o estado atual deixar */
static inline void hero_state(Hero *h, s32 next)
{
    State *s = h->states[h->state];
    VE *e = (VE *)(s->vt + 0x28);

    if (((s32 (*)(void *, s32))e->f)((char *)s + e->d, next))
        h->next = next;
}

#define BONE(bone, out) { \
    void *m_ = MODEL(self); \
    void *k_; \
    s32 yaw_; \
    S(0x50) = *POS(self); \
    yaw_ = vint(self, 0x18); \
    k_ = ANIM(self); \
    FUN_0017e2c0(m_, BYREF_ARG(S(0x50)), yaw_, k_, bone, out, 0, vflt(self, 0x78)); }

void FUN_002f0150(Self *self)
{
    Frame fr;
    s32 i, j;

    D_003F7EA8.n = 0;
    self->radius += 0.5f;
    self->ang += 0x5DC;
    if (self->ang > 0xFFFE)
        self->ang = 0;
    if (self->radius > 50.0f) {
        D_003F9C10[1] = 0;
        D_003F9C10[0] = 0;
        if ((s32)((u32)irand() % 100) < 66)
            FUN_002f19f8(self);
        else
            FUN_002f1528(self, 0);
    } else {
    if (self->radius > 30.0f) {
        s32 a = (self->radius - 30.0f) / 30.0f * -40.0f + 40.0f;

        if (a <= 0)
            a = 0;
        FUN_0018b530(D_006CC860, 65, 65, 255, a, 100, 200, 200, 40.0f, 150.0f, 0.0f, 0, 1, 1, 6, 0);
    }
    if (self->radius < 35.0f) {
        V3 *p = &S(0x30);

        v3_set(p, 0.0f, 0.0f, 0.0f);
        v3_set(&S(0x40), 0.0f, 0.0f, 0.0f);
        BONE(1, p)
        BONE(0, &S(0x40))
        for (i = 0; i < 10; i++) {
            particle_add(D_006CC7B0, &S(0x30), &D_004D5838, 0.0f);
            particle_add(D_006CC7B0, &S(0x40), &D_004D5838, 0.0f);
        }
    }
    if (self->radius < 25.0f) {
        V3 *p;
        V3 *q;
        s32 k;
        f32 reach;

        {
            f32 c = FUN_00142c98(self->ang);
            f32 s = FUN_00142d50(self->ang);

            S(0x30).x = c;
            S(0x30).y = s;
            p = &S(0x30);
            p->z = 0.0f;
        }
        v3_scale(p, self->radius);
        q = POS(self);
        v3_sum(&S(0x40), q, p);
        S(0x40).z += vflt(self, 0x38) * 0.5f;
        q = POS(self);
        v3_dif(&S(0x60), q, p);
        S(0x60).z += vflt(self, 0x38) * 0.5f;
        S(0x70) = S(0x30);
        S(0x70).z = 0.0f;
        v3_norm(&S(0x80), &S(0x70));
        v3_scale(&S(0x70), 100.0f);
        for (k = 0; k < 6; k++) {
            v3_scale(&S(0x70), 0.6f);
            v3_neg(&S(0x80), &S(0x70));
            particle_add(D_006CC860, &S(0x40), &S(0x70), 0.0f);
            particle_add(D_006CC860, &S(0x60), &S(0x80), 0.0f);
        }
        reach = self->radius + 60.0f;
        for (j = 0; j < 2; j++) {
            s32 wait;

            if (actor_get_flags(D_006C2D60[j].obj) & 0x800000)
                continue;
            wait = 10;
            if (self->t > wait) {
                f32 d = FUN_002ca018(self, j);

                if (d < reach && !D_003F9C10[j]) {
                        D_003F9C10[j] = 1;
                        if (D_006C2D60[j].obj != self->target) {
                            V3 *a = POS(D_006C2D60[j].obj);
                            V3 *b = POS(self);

                            v3_dif(&S(0x80), a, b);
                            v3_norm(&S(0x90), &S(0x80));
                            v3_scale(&S(0x80), 60.0f);
                            FUN_00128150(D_006C2D60[j].obj, 0x1E, &S(0x80), 0, 0, 1);
                            if (d < reach * 0.7f) {
                                if ((s32)((u32)irand() % 100) < 65) {
                                    FUN_00163408(50.0f, 50.0f, D_006C2D60[j].obj, self, 0x10000000, 0, 0, 0, 0);
                                } else {
                                    hero_state(D_006C2D60[j].obj, 2);
                                    FUN_00163408(20.0f, 20.0f, D_006C2D60[j].obj, self, 0, 0, 0, 0, 0);
                                }
                            }
                        }
                } else {
                    D_003F9C10[j] = 0;
                }
            }
        }
    }
    }
    D_003F7EA8.n = 1;
}
