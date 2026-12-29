/* FUN_00307240: um passo de uma acao com duracao: vira o ator para o alvo (handle em 0x470), encerra quando chega
 * perto e, a cada dois quadros na parte final, solta um efeito. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { char *vt; } Obj;
typedef struct H { void *p; } __attribute__((aligned(16))) H;
typedef struct Mtx { V3 r0, r1, r2, pos; } Mtx;

typedef struct Self {
    s32 fim;            /* 0x00 */
    char p4[8];
    s32 segue;          /* 0x0C */
} Self;

typedef void *(*PFP)(void *);

extern s32 D_003F736C;
extern f32 D_006CDB40[];
extern f32 D_006CDBF0[];
extern char D_003E9E48[];

extern void *handle_target(void *);
extern void handle_set(H *, void *);
extern void list_free_all(void *);
extern s32 lib_fixunssfsi(f32);
extern void FUN_00305a18(Obj *, V3 *, s32);
extern void FUN_001a5b60(void *, Obj *);
extern Mtx FUN_00189318(Obj *, s32);
extern void *FUN_0017b380(s32);
extern void ActorProjectile_construct_0027bd50(void *, Obj *, V3 *, V3 *, s32, char *);
extern f32 sqrtf(f32);

static inline V3 *o_pos(void *o)
{
    VE *e = (VE *)(((Obj *)o)->vt + 8);

    return ((PFP)e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3_copia(V3 *r, V3 *a) { v3_set(r, a->x, a->y, a->z); }
static inline V3 *mtx_pos(Mtx *m) { return &m->pos; }
static inline V3 *mtx_frente(Mtx *m) { return &m->r2; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}
static inline s32 resto(s32 a, s32 b) { return a % b; }
static inline f32 len2(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y); }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

/* Normaliza no lugar e devolve a copia (retorno por valor do C++). */
static inline V3 v3_normalize(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    return *v;
}

s32 GuardianAttackState_GatlinAttack_v4(Self *self, Obj *o)
{
    H h;
    V3 d;
    V3 p;

    if (!(D_003F736C < self->fim))
        return 0;
    h.p = 0;
    handle_set(&h, handle_target((char *)o + 0x470));
    {
        V3 *a = o_pos(handle_target(&h));
        V3 *b = o_pos(o);

        v3_set(&d, a->x - b->x, a->y - b->y, 0.0f);
    }
    if (!(d.x == d.z && d.y == d.z)) {
        if ((!self->segue && len2(&d) < D_006CDB40[0]) || (self->segue && len2(&d) < D_006CDBF0[0])) {
            list_free_all(&h);
            return 0;
        }
        if (self->segue) {
            p = v3_normalize(&d);
            FUN_00305a18(o, &d, 0);
        }
    }
    if (!self->segue) {
        if (D_003F736C == self->fim - 65)
            FUN_001a5b60((char *)o + 0x1D8, o);
    }
    if (resto(D_003F736C, 2) == 0 && self->fim - 65 < D_003F736C) {
        Mtx m = FUN_00189318(o, 3);
        V3 dir;

        {
            Mtx *pm = &m;

            v3_set(&p, pm->pos.x, pm->pos.y, pm->pos.z);
            v3_set(&dir, pm->r2.x, pm->r2.y, pm->r2.z);
        }
        if (self->segue) {
            V3 *q = o_pos(handle_target(&h));
            V3 dif;
            V3 alvo;
            V3 alto;

            alto.x = 0.0f;
            alto.y = 0.0f;
            alto.z = 36.0f;
            v3_add(&alvo, q, &alto);
            v3_sub(&dif, &alvo, &p);
            dir = dif;
            dif = v3_normalize(&dir);
        }
        ActorProjectile_construct_0027bd50(FUN_0017b380(0xD0), o, &p, &dir, 0x10, D_003E9E48);
    }
    list_free_all(&h);
    return 1;
}
