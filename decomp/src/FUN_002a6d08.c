#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_002a6d08: anéis que descem em volta do dono e faíscas em posições aleatórias. */

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Obj {
    VE *vt;                 /* 0x00 */
    s16 angulo;             /* 0x04 */
    char p6[6];
    f32 altura;             /* 0x0C */
    char p10[8];
    f32 raio;               /* 0x18 */
    char p1C[0x40];
    s32 estado;             /* 0x5C */
} Obj;

typedef struct Self {
    Obj *dono;              /* 0x00 */
    s32 p4;
    f32 z[24];              /* 0x08 */
    s32 ids[24];            /* 0x68 */
    s32 n;                  /* 0xC8 */
} Self;

extern struct { u32 v; } D_003F7278;
extern char D_006CA9B8[];
extern V3 D_004D5838;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 FUN_0018edf8(s32);
extern void FUN_0018ee58(s32, V3 *, V3 *, s32, s32);
#ifdef __mips__
extern s32 FUN_0018eb40(f32, V3 *, V3 *, s32, s32, f32, u32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif
extern void particle_add(void *, V3 *, V3 *, f32);

static inline u32 rnd(void)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return D_003F7278.v >> 16;
}

static inline f32 rndf(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline f32 faixa(f32 min, f32 max)
{
    return min + rndf() * (max - min);
}

static inline V3 *posicao(Obj *o)
{
    VE *e = &o->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_scale(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void frente(V3 *d, Obj *o)
{
    f32 s = FUN_00142d50(o->angulo);
    f32 c = FUN_00142c98(o->angulo);

    v3_set(d, s, -c, 0.0f);
}

void ElectricalFieldEffect_v2(Self *self)
{
    V3 a;
    V3 b;
    f32 passo;
    s32 i;
    s32 j;
    s32 n;

    if (self->dono->estado == 2)
        return;
    a = *posicao(self->dono);
    b = *posicao(self->dono);
    {
        V3 off;

        {
            V3 dir;

            frente(&dir, self->dono);
            v3_scale(&off, &dir, self->dono->raio);
            v3_add(&a, &a, &off);
        }
        {
            V3 dir;

            frente(&dir, self->dono);
            v3_scale(&off, &dir, self->dono->raio);
            v3_sub(&b, &b, &off);
        }
    }
    passo = self->dono->altura / 3.0f * 0.016666668f;
    for (i = 0; i < self->n; i++) {
        a.z = b.z = self->z[i];
        if (FUN_0018edf8(self->ids[i]) == 0)
#ifdef __mips__
            self->ids[i] = FUN_0018eb40(0.0f, &a, &b, 0xFA, 4, 0.0f, 0xFF7864FF);
#else
            self->ids[i] = FUN_0018eb40(&a, &b, 0xFA, 4, 0xFF7864FF, 0.0f, 0.0f);
#endif
        else
            FUN_0018ee58(self->ids[i], &a, &b, 0xC8, 0xFA);
        self->z[i] -= passo;
        if (self->z[i] < posicao(self->dono)->z - 10.0f)
            self->z[i] = posicao(self->dono)->z + self->dono->altura;
    }
    n = (s32)(self->dono->altura / 12.0f * 2.0f);
    for (j = 0; j < n; j++) {
        V3 p;
        V3 off;
        V3 dir;

        p = *posicao(self->dono);
        p.z += faixa(0.0f, self->dono->altura);
        frente(&dir, self->dono);
        v3_scale(&off, &dir, faixa(-self->dono->raio, self->dono->raio));
        v3_add(&p, &p, &off);
        particle_add(D_006CA9B8, &p, &D_004D5838, 0.0f);
    }
}
