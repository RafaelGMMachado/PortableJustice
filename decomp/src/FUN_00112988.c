/* FUN_00112988: construtor da fita sobre uma curva de Bezier: 16 elementos, duas matrizes, os pontos de
 * controle e a malha de `rows` linhas de `n` amostras. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct Elem { char p[0x30]; } Elem;
typedef struct Sample {
    V3 pos;                 /* 0x00 */
    char p0C[4];
    V3 prev;                /* 0x10 */
    char p1C[0x14];
} Sample;                   /* 0x30 */

typedef struct Ribbon {
    Elem e[16];             /* 0x000 */
    Mat34 m0;               /* 0x300 */
    Mat34 m1;               /* 0x330 */
    V3 p0, p1, p2, p3;      /* 0x360 */
    V3 v390;                /* 0x390 */
    Sample *out;            /* 0x39C */
    s32 x3A0, x3A4;
    u32 n;                  /* 0x3A8 */
    u32 rows;               /* 0x3AC */
    s32 x3B0;
    f32 dx;                 /* 0x3B4 */
    f32 dz;                 /* 0x3B8 */
    f32 len;                /* 0x3BC */
    f32 f3C0, f3C4, f3C8;
    s32 x3CC;
    char *vt;               /* 0x3D0 */
} Ribbon;

extern char D_003B1AD0[], D_003F6E80[];
extern f32 sqrtf(f32);
extern char *FUN_003811b0(Elem *);
extern void *FUN_0017b478(s32, char *);
extern void ClothBase_v3(Ribbon *);

/* bytes de uma coluna; o inline impede o cc1 de reassociar a conta */
static inline u32 row_size(u32 rows)
{
    return rows * sizeof(Sample);
}

Ribbon *ClothBase_construct(Ribbon *self, s32 a1, s32 a2, const Mat34 *m, const V3 *p0, const V3 *p1, const V3 *p2,
                     const V3 *p3, u32 n, u32 rows, const V3 *v, f32 dx, f32 dz, f32 f3C0, f32 f3C4)
{
    u32 i, j;

    self->vt = D_003B1AD0;
    {
        Elem *e = self->e;
        s32 k = 15;

        do {
            FUN_003811b0(e);
            k--;
            e++;
        } while (k != -1);
    }
    self->m0 = *m;
    self->m1 = *m;
    self->p0 = *p0;
    self->p1 = *p1;
    self->p2 = *p2;
    self->p3 = *p3;
    self->v390 = *v;
    self->x3A0 = a1;
    self->x3A4 = a2;
    self->n = n;
    self->rows = rows;
    self->x3B0 = 0;
    self->dx = dx;
    self->dz = dz;
    self->f3C0 = f3C0;
    self->f3C4 = f3C4;
    self->f3C8 = 0.01f;
    self->x3CC = 0;
    self->len = sqrtf(dx * dx + dz * dz);
    self->out = FUN_0017b478(self->n * row_size(self->rows), D_003F6E80);
    ClothBase_v3(self);
    for (i = 1; i < self->rows; i++) {
        for (j = 0; j < self->n; j++) {
            u32 k = i * self->n + j;

            self->out[k].pos = self->out[k - self->n].pos;
            self->out[k].pos.z -= self->dz;
            self->out[k].prev = self->out[k].pos;
        }
    }
    return self;
}
