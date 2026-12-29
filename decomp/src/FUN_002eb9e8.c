/* FUN_002eb9e8: estado de ataque de um chefe: fixa a direção e, em quadros marcados, solta golpes cada vez mais longe
 * à frente, com desvio aleatório. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* No jogo os ponteiros têm 32 bits; os comentários são os deslocamentos originais. */
typedef struct Self {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p6[0x48A];
    s32 t;                  /* 0x490 */
    char p494[0x84];
    s32 f518;               /* 0x518 */
    char p51C[0x4C];
    V3 dir;                 /* 0x568 */
} Self;

typedef void *(*PFP)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *vget(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))

extern struct { u32 seed; } D_003F7278;
extern char D_003E88E8[];

extern s32 FUN_002ca3d0(void *, s32);
extern void FUN_002cae10(void *, char *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_002f19f8(void *);
extern s32 FUN_00126068(void *, s32, V3 *, s32, f32);
extern s32 lib_fixunssfsi(f32);
extern void FUN_002f1528(void *, s32);

static inline s32 irand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}
static inline f32 frnd(void) { return irand() * (1.0f / 65536.0f); }
static inline f32 srnd(void) { return frnd() * 2.0f - 1.0f; }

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
static inline void v3_norm(V3 *out, V3 *a)
{
    V3 *v = a;
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

/* cada vetor ocupa 16 bytes; os trechos da função dividem as vagas */
typedef struct V3S { V3 v; s32 pad; } V3S;
typedef struct Frame { V3S s[5]; } Frame;
#define S(off) (fr.s[(off) >> 4].v)

void FUN_002eb9e8(Self *self)
{
    Frame fr;
    V3 *pos;
    f32 u;
    s32 lim;

    if (self->dir.x == 0.0f) {
        if (FUN_002ca3d0(self, 3) < 5 && !self->f518) {
            f32 c, s;

            FUN_002cae10(self, D_003E88E8);
            c = FUN_00142c98(self->yaw);
            s = FUN_00142d50(self->yaw);
            v3_set(&S(0x00), c, s, 0.0f);
            self->dir = S(0x00);
            self->t = 0;
        } else {
            lim = 0x5A;
            if (self->t > lim)
                FUN_002f19f8(self);
        }
    } else {
    u = 7281.5557f;
    if (self->t == 0x1E) {
        pos = POS(self);
        v3_mul(&S(0x10), &self->dir, 50.0f);
        v3_sum(&S(0x00), pos, &S(0x10));
        FUN_00126068(self, 0, &S(0x00), 1, u);
    } else if (self->t == 0x26) {
        pos = POS(self);
        v3_mul(&S(0x20), &self->dir, 100.0f);
        v3_sum(&S(0x00), pos, &S(0x20));
        FUN_00126068(self, 0, &S(0x00), 1, u * 2.0f);
    } else if (self->t == 0x2D) {
        pos = POS(self);
        v3_mul(&S(0x10), &self->dir, 150.0f);
        v3_sum(&S(0x00), pos, &S(0x10));
        FUN_00126068(self, 0, &S(0x00), 1, u * 3.0f);
        v3_set(&S(0x40), srnd(), srnd(), srnd());
        v3_norm(&S(0x30), &S(0x40));
        v3_mul(&S(0x10), &S(0x30), 12.0f);
        v3_sum(&S(0x00), &S(0x00), &S(0x10));
        FUN_00126068(self, 0, &S(0x00), 1, u * 4.0f);
    } else if (self->t == 0x32) {
        pos = POS(self);
        v3_mul(&S(0x10), &self->dir, 200.0f);
        v3_sum(&S(0x00), pos, &S(0x10));
        FUN_00126068(self, 0, &S(0x00), 1, u * 5.0f);
        v3_set(&S(0x30), srnd(), srnd(), srnd());
        v3_norm(&S(0x20), &S(0x30));
        v3_mul(&S(0x10), &S(0x20), 12.0f);
        v3_sum(&S(0x00), &S(0x00), &S(0x10));
        FUN_00126068(self, 0, &S(0x00), 1, u * 6.0f);
    } else if (self->t == 0x3B) {
        pos = POS(self);
        v3_mul(&S(0x10), &self->dir, 250.0f);
        v3_sum(&S(0x00), pos, &S(0x10));
        FUN_00126068(self, 0, &S(0x00), 1, u * 7.0f);
        v3_set(&S(0x30), srnd(), srnd(), srnd());
        v3_norm(&S(0x20), &S(0x30));
        v3_mul(&S(0x10), &S(0x20), 12.0f);
        v3_sum(&S(0x00), &S(0x00), &S(0x10));
        FUN_00126068(self, 0, &S(0x00), 1, u * 8.0f);
        v3_set(&S(0x30), srnd(), srnd(), srnd());
        v3_norm(&S(0x20), &S(0x30));
        v3_mul(&S(0x10), &S(0x20), 12.0f);
        v3_sum(&S(0x00), &S(0x00), &S(0x10));
        FUN_00126068(self, 0, &S(0x00), 1, u * 9.0f);
    } else if (self->t >= 0x3C) {
        FUN_002f1528(self, 1);
    }
    }
}
