#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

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

static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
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

static inline void v3_norm1(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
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

extern u32 D_003F7278;

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

/* sorteia um vetor na esfera unitaria */
static inline void randdir(V3 *out)
{
    do {
        out->x = 2.0f * frand() - 1.0f;
        out->y = 2.0f * frand() - 1.0f;
        out->z = 2.0f * frand() - 1.0f;
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

static inline void randvec(V3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    randdir(out);
}

typedef struct Clock { s32 frame; } Clock;
extern Clock D_003F736C;
extern V3 D_006BC8F0;
extern char D_003DBA50[];
extern f32 sqrtf(f32);
extern void FUN_00207030(Bat *, BatFlock *);
extern V3 FUN_00207150(Bat *, BatFlock *);
extern V3 FUN_00207548(Bat *, BatFlock *);
extern V3 FUN_00207750(Bat *, BatFlock *);
extern V3 FUN_00207960(Bat *, BatFlock *);
extern void FUN_00206fd8(Bat *, V3 *, BYREF(V3));
extern char *FUN_001c0498(s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);

static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

/* sorteia uma direcao de modulo 1 */
static inline void randunit(V3 *out)
{
    V3 r;
    f32 x = 2.0f * frand() - 1.0f;
    f32 y = 2.0f * frand() - 1.0f;
    f32 z = 2.0f * frand() - 1.0f;

    v3_set(&r, x, y, z);
    v3_norm(out, &r);
}

/* Atualiza um morcego: soma as regras do bando e trata os 3 estados (vagar, atacar o alvo, afastar-se). */
void FUN_002063e8(Bat *self, BatFlock *flock)
{
    V3 acc;
    V3 v;
    V3 t;
    void *snd;

    v3_zero(&acc);
    if (!(D_003F736C.frame & 1)) {
        FUN_00207030(self, flock);
        v = FUN_00207150(self, flock);
        FUN_00206fd8(self, &acc, BYREF_ARG(v));
        v = FUN_00207548(self, flock);
        FUN_00206fd8(self, &acc, BYREF_ARG(v));
        v = FUN_00207750(self, flock);
        FUN_00206fd8(self, &acc, BYREF_ARG(v));
        v = FUN_00207960(self, flock);
        FUN_00206fd8(self, &acc, BYREF_ARG(v));
    }
    snd = lump_get_entry(FUN_001c0498(2), D_003DBA50, 1);
    if (self->state == 0) {
        if (!(rnd() & 7) && D_003F736C.frame % (s32)(rnd() % 20 + 5) == 0) {
            v = self->pos;
            FUN_001a4640(snd, &v, 1.0f);
        }
        v = flock->dir;
        FUN_00206fd8(self, &acc, BYREF_ARG(v));
        {
            V3 r;
            V3 q;

            randvec(&r);
            t = r;
            v3_mul(&v, &t, 3.0f);
            FUN_00206fd8(self, &acc, BYREF_ARG(v));
            q = flock->target;
            v3_sub(&t, &q, &self->pos);
            if (v3_len(&t) < 500.0f && self->timer == 0) {
                self->state = 1;
                self->timer = D_003F736C.frame;
                v3_zero(&t);
                self->vel = t;
            }
        }
    } else if (self->state == 1) {
        if (rnd() % 20 == 0 && D_003F736C.frame % (s32)(rnd() % 30 + 5) == 0) {
            v = self->pos;
            FUN_001a4640(snd, &v, 0.5f);
        }
        if (D_003F736C.frame - self->timer < flock->time) {
            V3 r;
            V3 up;

            r = flock->target;
            v3_set(&up, 0.0f, 0.0f, 30.0f);
            v3_add(&t, &r, &up);
            v3_sub(&v, &t, &self->pos);
            v3_norm1(&v);
            t = v;
            FUN_00206fd8(self, &acc, BYREF_ARG(v));
        } else {
            self->state = 2;
            t = flock->target;
            v3_sub(&v, &D_006BC8F0, &t);
            t = v;
            flock->dir = t;
            self->timer = 60;
        }
    } else if (self->state == 2) {
        if (rnd() % 20 == 0 && D_003F736C.frame % (s32)(rnd() % 30 + 5) == 0) {
            v = self->pos;
            FUN_001a4640(snd, &v, 0.5f);
        }
        self->timer--;
        v = flock->dir;
        FUN_00206fd8(self, &acc, BYREF_ARG(v));
        if (D_003F736C.frame % 30) {
            randunit(&t);
            v3_mul(&v, &t, 250.0f);
            v3_add(&acc, &acc, &v);
        }
    }
    if (v3_len(&acc) > flock->maxAccel) {
        v3_setlen(&acc, &v, flock->maxAccel);
    }
    v3_acc(&self->vel, &acc);
    self->speed = v3_len(&self->vel);
    if (self->speed > flock->maxSpeed) {
        v3_setlen(&self->vel, &v, flock->maxSpeed);
        self->speed = flock->maxSpeed;
    }
}
