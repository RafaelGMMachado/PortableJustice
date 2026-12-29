#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_001e2428: decide se o ator ataca o alvo (perto e à frente). */

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Handle { void *p; } Handle;

typedef struct Ator {
    VE *vt;
    char p4[0x3D8];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x27];
    u8 b407;            /* 0x407 */
} Ator;

typedef struct Self {
    VE *vt;                 /* 0x000 */
    char p4[0xCC];
    Handle alvo;            /* 0x0D0 */
    char pD4[0x68];
    Ator *ator;             /* 0x13C */
    char p140[0x2C];
    s32 espera;             /* 0x16C */
    char p170[0xC];
    u32 bit0 : 1;           /* 0x17C */
    u32 acao : 4;
} Self;

extern u32 D_003F7278;
extern Obj *handle_target(Handle *);
extern s32 lib_fixunssfsi(f32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 rndf(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline s32 tipo(Self *s)
{
    VE *e = &s->vt[6];

    return ((s32 (*)(void *))e->f)((char *)s + e->d);
}

static inline V3 *posicao(void *o)
{
    VE *e = &((Obj *)o)->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline Obj *corpo(Obj *o)
{
    VE *e = &o->vt[35];

    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
}

static inline void frente(V3 *out, Obj *o)
{
    VE *e = &o->vt[5];

    ((void (*)(V3 *, void *))e->f)(out, (char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline f32 v3_dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 rsqrtf(f32 sum)
{
    u32 bits = *(u32 *)&sum;
    f32 var = (f32)bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    return *(f32 *)&k;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    v3_scale(v, rsqrtf(v3_dot(v, v)));
    *out = *v;
}

s32 FUN_001e2428(Self *self)
{
    V3 d;
    V3 dir;
    V3 tmp;

    if (self->ator->f3DC != 0 && ((self->ator->b407 ^ 1) & 1))
        return 0;
    if (tipo(self) == 1 && rndf() > 0.3f)
        return 0;
    if (tipo(self) == 0 && rndf() > 0.5f)
        return 0;
    if (self->alvo.p != 0) {
        V3 *a = posicao(self->ator);
        V3 *b = posicao(handle_target(&self->alvo));
        f32 xy;
        f32 dot;
        V3 *pt;
        V3 *pd;

        v3_sub(&d, a, b);
        pt = &tmp;
        {
            frente(pt, corpo(handle_target(&self->alvo)));
            v3_norm(&dir, &tmp);
        }
        {
            pd = &d;
            xy = d.x * d.x + d.y * d.y;
            v3_scale(pd, rsqrtf(xy + d.z * d.z));
            tmp = *pd;
        }
        dot = v3_dot(&dir, &d);
        if (xy < 9216.0f && dot > 0.85f) {
            Ator *ator = self->ator;

            self->espera = 30;
            self->acao = 7;
            {
                VE *e = &ator->vt[48];
                char *th = (char *)ator + e->d;
                tmp = *posicao(handle_target(&self->alvo));

                ((void (*)(void *, s32, V3 *))e->f)(th, 0, pt);
            }
            return 1;
        }
    }
    return 0;
}
