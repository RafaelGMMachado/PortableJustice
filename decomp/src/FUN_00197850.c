/* FUN_00197850: estado 1 da corda: laço em espiral lançado do objeto (from->pos) para `target`; a cada quadro grava
 * posição e velocidade dos pontos. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Particle { V3 pos, vel; } Particle;
typedef struct Rope {
    s32 count;              /* 0x00 */
    char p04[0x10];
    Particle *p;            /* 0x14 */
    char p18[0xC];
    s32 state;              /* 0x24 */
    f32 length28;           /* 0x28: duração do estado 1 */
    f32 time2C;             /* 0x2C */
    char p30[4];
    f32 side34;             /* 0x34 */
    f32 twist38;            /* 0x38 */
    f32 length3C;           /* 0x3C: duração do estado 2 */
    f32 time40;             /* 0x40 */
    char p44[8];
    f32 twist4C;            /* 0x4C */
} Rope;
struct Node { char p0[0x24]; V3 pos; };

extern f32 sqrtf(f32);
extern f32 lib_sinf(f32);   /* seno */
extern s32 lib_fixunssfsi(f32);   /* float para inteiro sem sinal (libgcc) */

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}
static inline s32 *imax(s32 *a, s32 *b)
{
    return *a < *b ? b : a;
}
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
static inline void v3_cross(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline f32 v3_dot(const V3 *a, const V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}
static inline void v3_norm(V3 *v)
{
    v3_mul(v, invsqrt(v3_dot(v, v)));
}
static inline f32 lerp(f32 a, f32 b, f32 t)
{
    return a + t * (b - a);
}

void FUN_00197850(Rope *self, struct Node *from, V3 *target, f32 dt)
{
    V3 head;
    union { V3 v; V2 a; } u;
    V3 d20;
    V2 a30;
    s32 one, k, n, i;
    f32 t, y, dist, len, amp;

    v3_set(&head, from->pos.x, from->pos.y, from->pos.z);
    v3_sub(&d20, &head, &self->p[0].pos);
    v3_scale(&u.v, &d20, 1.0f / dt);
    self->p[0].vel = u.v;
    self->p[0].pos = head;
    t = self->time2C / self->length28;
    y = (self->twist38 * 6.0f + 12.566371f) * (t * t * t * t) + 4.3982297f;
    {
        union { V2 a; V3 v; } w = { { 0.0f, y } };
        V3 d50, up, side, tmp;
        V3 t9, tA, tB, tC, tD, tE, tF, tG;

        a30 = w.a;
        u.a = a30;
        v3_sub(&d50, target, &head);
        dist = sqrtf(v3_dot(&d50, &d50));
        one = 1;
        k = (s32)((u.a.y - u.a.x) / 3.1415927f);
        n = *imax(&one, &k);
        len = t * dist * 1.25f;
        len = fmin_s(len, dist + 12.0f);
        amp = (self->twist38 * 0.1f + 0.2f) * (dist / (f32)n);
        v3_set(&w.v, target->x - head.x, target->y - head.y, 0.0f);
        v3_norm(&w.v);
        up = w.v;
        v3_set(&up, 0.0f, 0.0f, 1.0f);
        v3_set(&side, 0.0f, 0.0f, 0.0f);
        v3_cross(&tmp, &w.v, &up);
        side = tmp;
        v3_norm(&side);
        tmp = side;
        v3_mul(&side, self->side34);
        for (i = 1; i < self->count; i++) {
            f32 f = ((f32)i + 1.0f) / (f32)self->count;
            f32 h = lerp(1.0f - f, f, t);
            f32 ang = lerp(u.a.x, u.a.y, f);

            tC = w.v;
            v3_scale(&tB, &tC, f * len);
            v3_add(&tA, &head, &tB);
            {
                f32 s = lib_sinf(ang);
                tE = up;
                v3_scale(&tD, &tE, s * h * amp);
            }
            v3_add(&t9, &tA, &tD);
            {
                f32 s = lib_sinf(f * f * 4.712389f);
                tG = side;
                v3_scale(&tF, &tG, s);
            }
            v3_add(&tmp, &t9, &tF);
            {
                f32 a = self->twist38 * 1.5f;
                tmp.z += a * lib_sinf((t + f) * 25.132742f) + 1.0f;
            }
            v3_sub(&tA, &tmp, &self->p[i].pos);
            v3_scale(&t9, &tA, 1.0f / dt);
            self->p[i].vel = t9;
            self->p[i].pos = tmp;
        }
    }
    self->time2C += dt;
    if (self->time2C >= self->length28)
        self->state = 0;
}
