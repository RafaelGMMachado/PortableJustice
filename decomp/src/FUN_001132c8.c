/* FUN_001132c8: passo de integracao de uma malha de pontos (tecido/corrente) com a matriz
 * do frame atual e do anterior. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[12]; } Mtx;

typedef struct {
    V3 pos;                     /* 0x00 */
    f32 pad0C;
    V3 old;                     /* 0x10 */
    f32 pad1C[5];
} Point;

typedef struct {
    char pad0[0x300];
    Mtx cur;                    /* 0x300 */
    Mtx prev;                   /* 0x330 */
    char pad360[0x39C - 0x360];
    Point *pts;                 /* 0x39C */
    char pad3A0[8];
    u32 cols;                   /* 0x3A8 */
    u32 rows;                   /* 0x3AC */
    char pad3B0[0x10];
    f32 gravity;                /* 0x3C0 */
    f32 damping;                /* 0x3C4 */
} Self;

extern void lib_memset(void *, s32, s32);
extern void FUN_00142708(Mtx *, Mtx *);
extern void FUN_00141618(Mtx *, Mtx *, Mtx *);
extern void FUN_00142640(V3 *, Mtx *, V3 *);

static inline void mat_clear(Mtx *m) { lib_memset(m, 0, 0x30); }
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }

/* *d = p * kp + q * kq; o endereco do destino e avaliado antes das contas (operador inline do C++). */
static inline void blend_to(V3 *d, V3 *sum, V3 *x, V3 *c, V3 *p, V3 *q, f32 kp, f32 kq)
{
    v3_scale(x, p, kp);
    v3_scale(c, q, kq);
    v3_add(sum, x, c);
    *d = *sum;
}

void FUN_001132c8(Self *self, f32 dt, f32 last, f32 blend)
{
    Mtx inv;
    Mtx delta;
    f32 keep = 1.0f - blend;
    f32 k;
    u32 i;

    mat_clear(&inv);
    FUN_00142708(&inv, &self->cur);
    mat_clear(&delta);
    FUN_00141618(&delta, &self->prev, &inv);
    self->prev = self->cur;
    i = self->cols;
    k = self->damping * dt / last;
    for (; i < self->rows * self->cols; i++) {
        Point *p = (Point *)(i * sizeof(Point) + (__PTRDIFF_TYPE__)self->pts);
        f32 g = self->gravity * dt;
        V3 next;
        V3 a;
        V3 vel;
        V3 b;
        V3 sum, x, ca, cb;

        v3_sub(&vel, &p->pos, &p->old);
        v3_scale(&a, &vel, k);
        v3_set(&next, p->pos.x + a.x, p->pos.y + a.y, p->pos.z + a.z + g);
        v3_set(&a, 0.0f, 0.0f, 0.0f);
        v3_set(&b, 0.0f, 0.0f, 0.0f);
        FUN_00142640(&a, &delta, &p->pos);
        FUN_00142640(&b, &delta, &next);
        v3_scale(&x, &self->pts[i].pos, keep);
        v3_scale(&ca, &a, blend);
        v3_add(&sum, &x, &ca);
        self->pts[i].old = sum;
        blend_to(&self->pts[i].pos, &sum, &x, &cb, &next, &b, keep, blend);
    }
}
