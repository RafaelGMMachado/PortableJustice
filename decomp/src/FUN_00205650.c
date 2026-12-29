#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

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

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((void *(*)(void *))e->f)((char *)o + e->d); }

extern char D_003B9340[], D_003DBA20[], D_003DBA30[], D_003DBA40[];
extern char D_003F8B38[], D_003F8B40[];
extern BatFlock *GameObject_construct_00188550(BatFlock *, char *, BYREF(V3), s32);
extern void StandardModel_construct_002bf378(void *);
extern void handle_set(void **, void *);
extern void *handle_target(void **);
extern void GameObject_v2(BatFlock *, V3 *);
extern V3 FUN_00188d68(BatFlock *);
extern void *FUN_0017c778(s32);
extern Bat *FUN_00206378(void *, V3 *, V3 *);
extern void *lump_get_entry(char *, char *, s32);
extern void StandardModel_v3(void *, void *);
extern void StandardModel_v5(void *, void *);
extern void FUN_00106570(Track *);
extern void FUN_00188fd0(BatFlock *, u64);
extern void FUN_00183178(BatFlock *);
extern void FUN_00181ce8(BatFlock *);

static inline void key_init(Key *k)
{
    k->res = 0;
    k->b = 0;
    k->flags = 0;
}

static inline void track_init(Track *t)
{
    Key *k;
    s32 n;

    t->f0 = 0;
    k = t->keys;
    n = 0;
    do {
        key_init(k);
        k++;
        n--;
    } while (n != -1);
    t->f5 = 1;
}

static inline void handle_init(void **h, void *p)
{
    *h = 0;
    handle_set(h, p);
}

static inline Bat **slot(Bat **a, s32 i) { return &a[i]; }

/* BatFlock::BatFlock: monta o bando de morcegos (alvo, direcao, parametros de voo, 2 morcegos iniciais e as 3 animacoes). */
BatFlock *BatFlock_construct(BatFlock *self, BYREF_PARAM(V3, pos), void *owner, V3 *target, s32 max, s32 time)
{ BYREF_LOCAL(V3, pos)
    V3 a;
    V3 b;
    V3 c;
    s32 i;

    GameObject_construct_00188550(self, D_003DBA20, BYREF_ARG(pos), 0);
    self->vt = D_003B9340;
    StandardModel_construct_002bf378(self->draw);
    {
        Track *t = self->track;
        s32 n = 2;

        do {
            track_init(t);
            t++;
            n--;
        } while (n != -1);
    }
    handle_init(&self->owner, owner);
    self->max = max;
    self->home = pos;
    self->time = time;
    self->target = *target;
    v3_set(&self->dir, 0.0f, 0.0f, 0.0f);
    if (self->owner) {
        v3_sub(&a, (V3 *)vptr(handle_target(&self->owner), 8), &self->home);
        self->dir = a;
    } else {
        v3_sub(&a, target, &self->home);
        self->dir = a;
    }
    v3_norm(&a, &self->dir);
    v3_mul(&b, &self->dir, 150.0f);
    v3_add(&a, &self->home, &b);
    GameObject_v2(self, &a);
    {
        s32 j;

        for (j = 0; j < 50; j++)
            self->bat[j] = 0;
    }
    for (self->n = 0; self->n < 2; self->n++) {
        V3 d = FUN_00188d68(self);
        Bat **s;

        v3_mul(&c, &d, 45.0f);
        v3_add(&b, &self->home, &c);
        c = self->dir;
        s = slot(self->bat, self->n);
        *s = FUN_00206378(FUN_0017c778(0x2C), &b, &c);
    }
    self->maxSpeed = 17.0f;
    self->minPct = 0.6f;
    self->maxPct = 0.7f;
    self->maxAccel = 11.9f;
    self->cruise = 8.5f;
    self->sepDist = 30.0f;
    self->sight = 100.0f;
    self->hops = 2;
    StandardModel_v3(self->draw, lump_get_entry(D_003DBA30, D_003F8B38, 1));
    StandardModel_v5(self->draw, lump_get_entry(D_003DBA30, D_003F8B40, 1));
    for (i = 0; i < 3; i++) {
        void *res = lump_get_entry(D_003DBA30, D_003DBA40, 1);

        FUN_00106570(&self->track[i]);
        self->track[i].keys[0].f8 = 1.0f;
        self->track[i].keys[0].f10 = 1.0f;
        self->track[i].keys[0].flags = 0x1205;
        self->track[i].keys[0].res = res;
        self->track[i].count = 1;
    }
    FUN_00188fd0(self, 0x200);
    FUN_00183178(self);
    FUN_00181ce8(self);
    return self;
}
