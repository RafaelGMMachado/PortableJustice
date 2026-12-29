#include "../include/common.h"

/* FUN_001136e0: relaxa a grade do tecido, célula a célula. */

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V4 { f32 x, y, z, w; } V4;

typedef struct Vert {
    V3 pos;
    char pC[0x24];
} Vert;

typedef struct Self {
    char p0[0x39C];
    Vert *verts;            /* 0x39C */
    char p3A0[8];
    u32 largura;            /* 0x3A8 */
    u32 altura;             /* 0x3AC */
    char p3B0[4];
    f32 fA;                 /* 0x3B4 */
    f32 fB;                 /* 0x3B8 */
    f32 fC;                 /* 0x3BC */
} Self;

extern void FUN_00113b48(Self *, V3 *, V3 *, V4 *, V4 *);

static inline void v3_zera(V3 *v, s32 n)
{
    s32 i;

    for (i = n - 1; i != -1; i--, v++) {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
    }
}

/* o inicializador (e nao as atribuicoes) emite o clobber que ordena as divisoes depois de `m` */
static inline V4 v4(f32 x, f32 y, f32 z, f32 w)
{
    V4 r = { x, y, z, w };

    return r;
}

static inline V4 massa(f32 x, f32 y, f32 z)
{
    return v4(x, y, z, z);
}

static inline V4 inversa(f32 x, f32 y, f32 z)
{
    V4 t = v4(x, y, z, z);

    return t;
}

void FUN_001136e0(Self *self)
{
    V3 p[4];
    V3 r[4];
    V4 m;
    V4 m0;
    u32 i;
    u32 j;

    v3_zera(p, 4);
    v3_zera(r, 4);
    m0 = massa(self->fB * 0.25f, self->fA * 0.25f, self->fC * 0.25f);
    m = m0;
    {
        V4 inv;
        inv = inversa(1.0f / self->fB, 1.0f / self->fA, 1.0f / self->fC);
        for (i = 0; i < self->altura - 1; i++) {
            Vert *a = &self->verts[i * self->largura];
            Vert *b = &self->verts[(i + 1) * self->largura];

            for (j = 0; j < self->largura - 1; j++, a++, b++) {
                p[0] = a->pos;
                r[0] = b->pos;
                p[1] = a[1].pos;
                r[1] = a->pos;
                p[2] = b->pos;
                r[2] = a[1].pos;
                p[3] = b[1].pos;
                r[3] = a->pos;
                FUN_00113b48(self, p, r, &m, &inv);
                a->pos = p[0];
                a[1].pos = p[1];
                b->pos = p[2];
                b[1].pos = p[3];
            }
            p[0] = b->pos;
            r[0] = a->pos;
            p[1] = b[-1].pos;
            r[1] = b->pos;
            p[2] = a->pos;
            r[2] = b[-1].pos;
            p[3] = a[-1].pos;
            r[3] = b->pos;
            FUN_00113b48(self, p, r, &m, &inv);
            b->pos = p[0];
            b[-1].pos = p[1];
            a->pos = p[2];
            a[-1].pos = p[3];
        }
    }
}
