/* FUN_00198a78: estado da corda em que ela se divide em `strands` fios pendurados em volta do objeto (from->pos): cada
 * ponto segue um círculo de raio `spread`, com atrito, gravidade e empurrões aleatórios espalhados pelos vizinhos.
 * Nomes são hipóteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Particle { V3 pos, vel; } Particle;
typedef struct Rope {
    s32 count;              /* 0x00 */
    char p04[0x10];
    Particle *p;            /* 0x14 */
    char p18[0x44];
    f32 spread;             /* 0x5C */
    s32 strands;            /* 0x60 */
} Rope;
struct Node { V3 r0, r1, r2, pos; };

extern struct { u32 s; } D_003F7278;
extern f32 D_003F737C;          /* gravidade */
extern f32 sqrtf(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}
static inline void v3_scale(V3 *r, const V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}
static inline void v3_mul(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}
static inline void v3_inc(V3 *v, const V3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}
static inline void v3_dec(V3 *v, const V3 *a)
{
    v->x -= a->x;
    v->y -= a->y;
    v->z -= a->z;
}
static inline f32 v3_dot(const V3 *a, const V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}
static inline u32 rnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}
static inline f32 rndf(void)
{
    return (f32)(s32)rnd() * 0.0000152587890625f;
}

void FUN_00198a78(Rope *self, struct Node *from, f32 dt)
{
    V3 back, up, right, head, base, vel, t60, t70, t80, pos, tA, tB, tC, tD;
    s32 seg, k, i, j, start, end, step, ang;
    f32 len, ratio, c, s, h, drop;

    seg = self->count / self->strands;
    v3_set(&back, -from->r1.x, -from->r1.y, -from->r1.z);
    v3_set(&up, -from->r2.x, -from->r2.y, -from->r2.z);
    v3_set(&right, from->r0.x, from->r0.y, from->r0.z);
    v3_set(&head, from->pos.x, from->pos.y, from->pos.z);
    t60 = right;
    v3_scale(&vel, &t60, self->spread);
    v3_sub(&base, &head, &vel);
    for (k = 0; k < self->strands; k++) {
        start = k * seg;
        if (k == self->strands - 1)
            seg += self->count % self->strands;
        end = start + seg;
        c = 1.0f / dt;
        v3_sub(&t70, &head, &self->p[start].pos);
        v3_scale(&vel, &t70, c);
        len = sqrtf(v3_dot(&vel, &vel));
        if (len > 500.0f)
            v3_mul(&vel, 500.0f / len);
        self->p[start].pos = head;
        ratio = ((f32)k + 1.0f) / (f32)self->strands;
        step = (s32)(65534.0f / ((f32)seg - 0.0f) + 0.5f);
        ang = step + 0xBFFE;
        for (i = start + 1; i != end; i++) {
            c = FUN_00142c98(ang);
            t80 = up;
            v3_scale(&t70, &t80, self->spread * c);
            s = FUN_00142d50(ang);
            pos = right;
            v3_scale(&t80, &pos, -self->spread * s);
            v3_add(&tA, &base, &t70);
            v3_add(&pos, &tA, &t80);
            h = (head.z - pos.z) * 0.5f;
            drop = ratio * h + h;
            pos.z -= drop;
            v3_mul(&self->p[i].vel, 0.8f);
            tB = vel;
            v3_scale(&tA, &tB, drop * 0.25f / self->spread);
            v3_dec(&self->p[i].vel, &tA);
            if (!(rnd() & 0x40)) {
                v3_set(&tD, 0.0f, 0.0f, 0.0f);
                do {
                    tD.x = 2.0f * rndf() - 1.0f;
                    tD.y = 2.0f * rndf() - 1.0f;
                    tD.z = 2.0f * rndf() - 1.0f;
                } while (v3_dot(&tD, &tD) > 1.0f);
                tC = tD;
                v3_scale(&tA, &tC, 10.0f);
                v3_inc(&self->p[i].vel, &tA);
                for (j = 0; j < 5; j++) {
                    v3_mul(&tA, 0.5f);
                    if (i - j >= 0)
                        v3_inc(&self->p[i - j].vel, &tA);
                    if (i + j < self->count)
                        v3_inc(&self->p[i + j].vel, &tA);
                }
            }
            self->p[i].vel.z += -D_003F737C * dt;
            self->p[i].pos = pos;
            v3_scale(&tA, &self->p[i].vel, dt);
            v3_inc(&self->p[i].pos, &tA);
            ang += step;
            ang %= 65534;
        }
    }
}
