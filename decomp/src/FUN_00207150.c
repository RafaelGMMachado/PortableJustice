#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Bat {
    V3 pos;             /* 0x00 */
    V3 vel;             /* 0x0C */
    f32 speed;          /* 0x18 */
    f32 dist;           /* 0x1C: distancia ate o vizinho */
    s32 state;          /* 0x20 */
    s32 timer;          /* 0x24 */
    struct Bat *near;   /* 0x28: vizinho mais proximo */
} Bat;

typedef struct Key {
    void *res;
    s32 b;
    f32 f8;
    s32 fC;
    f32 f10;
    char p14[8];
    s16 flags;
    s16 p1E;
} Key;

typedef struct Track {
    s32 f0;
    u8 count;
    u8 f5;
    Key keys[1];        /* 0x08 */
} Track;

typedef struct BatFlock {
    void *vt;           /* 0x000 */
    char p4[0x54];
    f32 maxSpeed;       /* 0x058 */
    f32 minPct;         /* 0x05C */
    f32 maxPct;         /* 0x060 */
    f32 maxAccel;       /* 0x064 */
    f32 cruise;         /* 0x068 */
    f32 sepDist;        /* 0x06C */
    f32 sight;          /* 0x070 */
    s32 hops;           /* 0x074 */
    char draw[0x30];    /* 0x078 */
    Track track[3];     /* 0x0A8 */
    void *owner;        /* 0x120: handle */
    Bat *bat[50];       /* 0x124 */
    s32 max;            /* 0x1EC */
    s32 n;              /* 0x1F0 */
    V3 home;            /* 0x1F4 */
    s32 time;           /* 0x200 */
    V3 target;          /* 0x204 */
    V3 dir;             /* 0x210 */
} BatFlock;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_acc(V3 *v, V3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

extern s32 lib_fixunssfsi(f32);

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

/* muda o modulo de v para k; tmp e o temporario do g++ */
static inline void v3_setlen(V3 *v, V3 *tmp, f32 k)
{
    v3_norm(tmp, v);
    v3_scale(v, k);
}

extern V3 D_004D5838;

/* Regra de separacao: aproxima ou afasta do centro dos vizinhos conforme a distancia. */
V3 FUN_00207150(Bat *self, BatFlock *flock)
{
    V3 r;
    V3 t;
    f32 k = self->dist / flock->sepDist;
    Bat *b;
    s32 n;
    s32 i;

    v3_set(&r, 0.0f, 0.0f, 0.0f);
    b = self->near;
    if (!b)
        return D_004D5838;
    n = 0;
    for (i = 0; i < flock->hops; i++) {
        if (b) {
            v3_acc(&r, &b->pos);
            n++;
            b = b->near;
        }
    }
    v3_scale(&r, 1.0f / (f32)n);
    v3_sub(&r, &r, &self->pos);
    if (k < flock->minPct)
        k = flock->minPct;
    else if (k > flock->maxPct)
        k = flock->maxPct;
    if (self->dist < flock->sepDist) {
        k = -k;
        v3_setlen(&r, &t, k);
    } else if (self->dist > flock->sepDist) {
        v3_setlen(&r, &t, k);
    } else {
        k = 0.0f;
        v3_setlen(&r, &t, k);
    }
    return r;
}
