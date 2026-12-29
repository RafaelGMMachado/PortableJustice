/* FUN_00388c68: um passo de simulação de uma corda de partículas (molas com amortecimento).
 * A primeira partícula é levada para `target`; as demais recebem a força das duas vizinhas e a
 * gravidade, são integradas e não podem se afastar mais que o comprimento de repouso da anterior.
 *
 * Igual à FUN_003895e8, mais a colisão com o chão (FUN_001b5ec0), que também freia x e y.
 *
 * Forma que imita o C++ (compilado como C): vetores e molas em `static inline`. Os blocos `{}`
 * em volta das somas e os temporários passados por valor definem os slots de pilha. */
#include "../include/function_names.h"
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct {
    V3 pos;                 /* 0x00 */
    V3 vel;                 /* 0x0C */
} Particle;                 /* 0x18 */

typedef struct {
    s32 count;              /* 0x00 */
    f32 mass;               /* 0x04 */
    s32 unk8;               /* 0x08 */
    f32 stiffness;          /* 0x0C */
    f32 damping;            /* 0x10 */
    Particle *p;            /* 0x14 */
} Rope;

extern f32 D_003F737C;          /* gravidade, subtraída de z */
extern u32 lib_fixunssfsi(f32);   /* conversão float -> u32 */
extern struct { void *p; } D_003F7368;
extern f32 world_ground_height(void *, V3 *, f32); /* altura do chão sob o ponto (hipótese) */

/* inverso da raiz quadrada aproximado pelos bits do float, sem iteração de Newton */
static inline f32 rsqrt_fast(f32 x) {
    union { f32 f; u32 u; } v;
    v.f = x;
    v.u = lib_fixunssfsi((f32)v.u * -0.5f + 1597358720.0f);
    return v.f;
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) {
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) {
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_add(V3 *r, const V3 *a, const V3 *b) {
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_scale(V3 *r, V3 v, f32 s) {
    v3_set(r, v.x * s, v.y * s, v.z * s);
}

static inline void v3_addeq(V3 *a, const V3 *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline f32 v3_dot(const V3 *a, const V3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* força de uma mola entre a vizinha (a) e a partícula atual (b) */
static inline void spring(V3 *out, V3 pa, V3 va, V3 pb, V3 vb, f32 rest, f32 k1, f32 k2) {
    V3 d;
    V3 dv;
    f32 len2;

    v3_sub(&d, &pa, &pb);
    len2 = v3_dot(&d, &d);
    if (__builtin_fabsf(len2) < 0.00001f) {
        v3_set(out, 0.0f, 0.0f, 0.0f);
    } else {
        len2 = rsqrt_fast(len2);            /* daqui em diante: 1 / comprimento */
        d.x *= len2;
        d.y *= len2;
        d.z *= len2;
        v3_sub(&dv, &vb, &va);
        {
            f32 dp = v3_dot(&dv, &d);       /* antes da cópia de `d` para o v3_scale */
            v3_scale(out, d, k1 * (1.0f / len2 - rest) - k2 * dp);
        }
    }
}

/* puxa a partícula para a distância `rest` da partícula j */
static inline void pull(V3 *dst, Rope *self, s32 j, const V3 *d, f32 rest, f32 len2) {
    V3 pos;
    V3 off;

    len2 = rest * rsqrt_fast(len2);
    v3_scale(&off, *d, len2);
    v3_add(&pos, &self->p[j].pos, &off);
    *dst = pos;
}

void FUN_00388c68(Rope *self, V3 *target, s32 unused, s32 first, s32 last, s32 step, f32 dt, f32 length) {
    V3 force;
    V3 delta;
    V3 tmp;
    s32 n;
    s32 i;
    f32 rest;
    f32 invmass;

    {
        f32 inv = 1.0f / dt;
        v3_sub(&delta, target, &self->p[first].pos);
        v3_set(&force, delta.x * inv, delta.y * inv, delta.z * inv);
    }
    self->p[first].vel = force;
    self->p[first].pos = *target;
    n = __builtin_abs((last - first) / step);
    rest = length / (f32)(n - 1);
    invmass = 1.0f / (self->mass / (f32)n);

    for (i = first + step; i != last; i += step) {
        f32 z = self->p[i].pos.z;
        s32 prev;
        s32 next;

        v3_set(&force, 0.0f, 0.0f, 0.0f);
        prev = i - step;
        if (prev >= 0 && prev < self->count) {
            spring(&tmp,
                   self->p[prev].pos,
                   self->p[prev].vel,
                   self->p[i].pos,
                   self->p[i].vel,
                   rest,
                   self->stiffness,
                   self->damping);
            v3_addeq(&force, &tmp);
        }
        next = i + step;
        if (next >= 0 && next < self->count) {
            spring(&tmp,
                   self->p[next].pos,
                   self->p[next].vel,
                   self->p[i].pos,
                   self->p[i].vel,
                   rest,
                   self->stiffness,
                   self->damping);
            v3_addeq(&force, &tmp);
        }
        force.z -= D_003F737C;
        {
            v3_scale(&tmp, force, invmass * dt);
            v3_addeq(&self->p[i].vel, &tmp);
        }
        {
            v3_scale(&tmp, self->p[i].vel, dt);
            v3_addeq(&self->p[i].pos, &tmp);
        }
        {
            f32 chao;
            tmp = self->p[i].pos;
            chao = world_ground_height(D_003F7368.p, &tmp, 6.0f);
            if (self->p[i].pos.z < chao) {
                self->p[i].pos.z = chao;
                self->p[i].vel.x -= self->p[i].vel.x * 0.5f;
                self->p[i].vel.y -= self->p[i].vel.y * 0.5f;
            }
        }
        if (z < self->p[i].pos.z && self->p[i].pos.z - z > 12.0f) {
            self->p[i].pos.z = z;
        }
        {
            f32 len2;
            v3_sub(&tmp, &self->p[i].pos, &self->p[prev].pos);
            len2 = v3_dot(&tmp, &tmp);
            if (rest * rest < len2) {
                /* `i - step` (e não `prev`) gera a cópia de registrador do original */
                pull(&self->p[i].pos, self, i - step, &tmp, rest, len2);
            }
        }
    }
}
