/* FUN_00131fd8: desenho de um efeito à frente do ator dono, recuado meio passo na direção dele, com a cor
 * do ator pela metade (hipótese). Mesmo trecho de cor da FUN_0011f5a0. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct C4 { s16 r, g, b, a; } C4;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct H { void *p; } H;

typedef struct Luz {
    s32 x0;
    u32 cor;         /* 0x04 */
    char p8[0x28];
    VE *vt;          /* 0x30 */
} Luz;

typedef struct Ator {
    Obj o;
    s16 ang;         /* 0x04 */
    char p6[0x82A];
    Luz *luz;        /* 0x830 */
} Ator;

struct Self {
    s32 x0;
    H h;             /* 0x04: handle do ator */
    char p8[8];
    void *anim;      /* 0x10 */
    void *tex;       /* 0x14 */
};

extern Ator *handle_target(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern V3 FUN_001894d0(void *, s32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00143508(Mat34 *, V3 *);
extern void FUN_00141bf0(void *, s32, s32);
extern void FUN_00172608(C4 *);
extern void FUN_0017e9c8(s32);
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, void *, s32, s32, s32);
extern void FUN_00172898(void);
extern void FUN_0017ea50(void);

/* chamada virtual: T = tipo devolvido, n = índice na vtable */
#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

static inline void c4_set(C4 *c, s32 r, s32 g, s32 b, s32 a)
{
    c->r = r;
    c->g = g;
    c->b = b;
    c->a = a;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void mzero(Mat34 *m) { lib_memset(m, 0, sizeof(Mat34)); }

static inline void v3_mul(V3 *r, V3 a, f32 k) { v3_set(r, a.x * k, a.y * k, a.z * k); }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

void EffectGlanternBlock_v1(struct Self *self)
{
    Ator *at = handle_target(&self->h);
    V3 dir;
    V3 org;
    Mat34 mtx;
    /* a e b: vetores e cores temporários, que no original dividem o mesmo espaço na pilha */
    union { V3 v; C4 c; } a;
    union { V3 v; C4 c; } b;

    {
        Luz *l = at->luz;
        ((void (*)(void *))l->vt[2].fn)((char *)l + l->vt[2].delta);
    }
    {
        f32 c = FUN_00142c98(at->ang);
        f32 s = FUN_00142d50(at->ang);
        v3_set(&dir, c, s, 0.0f);
    }
    org = FUN_001894d0(at, 1);
    mzero(&mtx);
    {
        v3_mul(&b.v, dir, 0.5f);
        v3_sub(&a.v, &org, &b.v);
        FUN_00143508(&mtx, &a.v);
    }
    FUN_00141bf0(&mtx, 2, VC(s32, at, 3));
    FUN_00141bf0(&mtx, 1, 0x4000);
    {
        u32 col = at->luz->cor;
        c4_set(&b.c, (col & 0xFF) >> 1, ((col >> 8) & 0xFF) >> 1, ((col >> 16) & 0xFF) >> 1, 0);
        a.c = b.c;
        FUN_00172608(&a.c);
    }
    FUN_0017e9c8(0x40);
    {
        b.v = *VC(V3 *, at, 1);

        /* só registrador (C23): mais um uso de self desempata s2/s3 com os endereços de a e b; não gera instrução */
        __asm__("" : "+m"(b) : "r"(self));
        gs_send_registers(self->anim, self->tex, 1, BYREF_ARG(b.v), &mtx, 0, -1, 0, 0);
    }
    FUN_00172898();
    FUN_0017ea50();
}
