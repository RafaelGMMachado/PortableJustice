#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct F4 { f32 a, b, c, d; } F4;
typedef struct Part {
    V3 pos;
    char pad[0x24];
} Part;
typedef struct Self {
    char pad0[0x39C];
    Part *grade;      /* 0x39C */
    char pad3A0[8];
    u32 largura;      /* 0x3A8 */
    u32 altura;       /* 0x3AC */
    char pad3B0[4];
    f32 f3B4;
    f32 f3B8;
    f32 f3BC;
} Self;

extern void FUN_00113b48(Self *, V3 *, V3 *, F4 *, F4 *);

static inline void zera(V3 *v)
{
    s32 i = 3;

    do {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        v++;
    } while (--i != -1);
}

static inline F4 f4(f32 a, f32 b, f32 c, f32 d)
{
    F4 r;

    r.c = c;
    r.d = d;
    r.a = a;
    r.b = b;
    return r;
}

static inline F4 meia(f32 x, f32 y, f32 z)
{
    F4 t;

    t = f4(x * 0.5f, y * 0.5f, z * 0.5f, z * 0.5f);
    return t;
}

static inline F4 inversa(f32 x, f32 y, f32 z)
{
    F4 t;

    t = f4(0.5f / x, 0.5f / y, 0.5f / z, 0.5f / z);
    return t;
}

static inline void relaxa(Self *self, V3 *q, V3 *r, F4 *meio, F4 *inv,
                          V3 *x, V3 *y, V3 *z, V3 *w)
{
    q[0] = *x;
    r[0] = *y;
    q[1] = *z;
    r[1] = *x;
    q[2] = *y;
    r[2] = *z;
    q[3] = *w;
    r[3] = *x;
    FUN_00113b48(self, q, r, meio, inv);
    *x = q[0];
    *z = q[1];
    *y = q[2];
    *w = q[3];
}

void FUN_00114020(Self *self)
{
    V3 q[4];
    V3 r[4];
    F4 meio;
    u32 i, j;

    zera(q);
    zera(r);
    meio = meia(self->f3B8, self->f3B4, self->f3BC);
    asm("" : "=m"(meio) : "m"(meio));
    {
    F4 pad;    /* reserva o slot 0x70 do original */
    F4 inv;
    inv = inversa(self->f3B8, self->f3B4, self->f3BC);
    {
    u32 h = self->altura - 2;
    if (h != 0) {
    j = 0;
    do {
        Part *a = &self->grade[j * self->largura];
        Part *c = &self->grade[(j + 2) * self->largura];

        for (i = 0; i < self->largura - 2; i++) {
            relaxa(self, q, r, &meio, &inv, &a->pos, &c->pos, &a[2].pos, &c[2].pos);
            a++;
            c++;
        }
        relaxa(self, q, r, &meio, &inv, &c[1].pos, &a[1].pos, &c[-1].pos, &a[-1].pos);
        j++;
    } while (j < self->altura - 2);
    }
    }
    }
}
