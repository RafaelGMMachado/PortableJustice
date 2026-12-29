/* FUN_002fdb68: um passo do voo atras do alvo: aponta, anda, marca o impacto e encerra pelo tempo. Nomes sao
 * hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Ator {
    char *vt;               /* 0x000 */
    char p4[0x55];
    u8 f59;                 /* 0x059 */
    char p5A[0x1FA];
    s32 f254;               /* 0x254 */
} Ator;

typedef struct Self {
    Ator *o;                /* 0x00 */
    char p4[0xC];
    V3 pos;                 /* 0x10 */
} Self;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef V3 (*PFV3)(void *);
typedef V3 (*PFV3A)(void *, void *);
typedef void (*PFOut)(V3 *, void *);
typedef void (*PFOutA)(V3 *, void *, void *);
typedef void (*PFV)(void *);
typedef void (*PFVP)(void *, V3 *);

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

extern s32 lib_fixunssfsi(f32);
extern f32 sqrtf(f32);
extern s64 actor_get_flags(void *);
extern void FUN_002fabc8(Ator *, V3 *, f32);
extern void FUN_00186828(Ator *, V3 *, s32, s32, void **, s32);
extern void FUN_002fe108(Self *);
extern s32 FUN_002fe1a8(Self *, s32);

static inline void *vget(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 vgetf(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
static inline V3 *o_pos(void *o) { return vget(o, 0x8); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline V3 v3_normalize(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    return *v;
}

/* Retorno de struct gravado direto no destino (no EE o ponteiro vai em a0). */
static inline void passo_de(V3 *r, void *o, void *arg)
{
    VE *e = VENT(o, 0x40);
#ifdef __mips__
    ((PFOutA)e->f)(r, (char *)o + e->d, arg);
#else
    *r = ((PFV3A)e->f)((char *)o + e->d, arg);
#endif
}

static inline void ponto_de(V3 *r, void *o)
{
    VE *e = VENT(o, 0x28);
#ifdef __mips__
    ((PFOut)e->f)(r, (char *)o + e->d);
#else
    *r = ((PFV3)e->f)((char *)o + e->d);
#endif
}

static inline void chama10(void *o) { VE *e = VENT(o, 0x10); ((PFV)e->f)((char *)o + e->d); }

void TheKeyStateMove_v3(Self *self)
{
    V3 passo;
    V3 d;
    V3 t;

    self->pos = *o_pos(self->o);
    if (vget(vget(vget(self->o, 0x120), 0x60), 0x18)) {
        f32 k;
        void *s = vget(vget(self->o, 0x120), 0x40);
        void *arg;
        VE *e = VENT(s, 0x40);
        char *th = (char *)s + e->d;
        void *found;

        arg = vget(self->o, 0x18);
#ifdef __mips__
        ((PFOutA)e->f)(&passo, th, arg);
#else
        passo = ((PFV3A)e->f)(th, arg);
#endif
        k = vgetf(self->o, 0x78) * sqrtf(passo.x * passo.x + passo.y * passo.y + passo.z * passo.z);
        {
            V3 *r = &t;

            ponto_de(r, vget(vget(self->o, 0x120), 0x60));
        }
        v3_sub(&d, &t, o_pos(self->o));
        t = v3_normalize(&d);
        FUN_002fabc8(self->o, &d, 0.1f);
        v3_set(&t, d.x * k, d.y * k, d.z * k);
        passo = t;
        found = 0;
        FUN_00186828(self->o, &passo, 0, 0, &found, 0);
        if (found) {
            if (actor_get_flags(found) & 0x200000000LL) {
                self->o->f254 = 1;
                self->o->f59 = 4;
            }
        }
        t = *o_pos(self->o);
        t.z = vgetf(vget(self->o, 0x138), 0x80);
        {
            Ator *o = self->o;
            VE *f = VENT(o, 0x10);

            ((PFVP)f->f)((char *)o + f->d, &t);
        }
    }
    FUN_002fe108(self);
    if (FUN_002fe1a8(self, 0x3C)) {
        self->o->f254 = 1;
        self->o->f59 = 4;
        chama10(vget(vget(self->o, 0x120), 0x60));
    }
    if (!vget(vget(vget(self->o, 0x120), 0x60), 0x18))
        self->o->f59 = 0;
}
