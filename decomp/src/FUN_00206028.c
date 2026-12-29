#include "../include/function_names.h"
#include "../include/common.h"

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

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { VE *e = VENT(o, off); return ((f32 (*)(void *))e->f)((char *)o + e->d); }

extern s32 D_003F736C;
extern f32 D_003A9E10[];
extern s32 anim_advance(Track *, f32, void *, void *, void *);
extern V3 FUN_00188d68(BatFlock *);
extern void *FUN_0017c778(s32);
extern Bat *FUN_00206378(void *, V3 *, V3 *);
extern void FUN_002063e8(Bat *, BatFlock *);
extern void *handle_target(void **);

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void set_pos(void *o, V3 *p) { VE *e = VENT(o, 0x10); ((void (*)(void *, V3 *))e->f)((char *)o + e->d, p); }

static inline Bat **slot(Bat **a, s32 i) { return &a[i]; }

/* Atualiza o bando: anda as animacoes, cria morcegos ate o maximo, move cada um e segue o dono. */
void BatFlock_v23(BatFlock *self)
{
    V3 p;
    V3 d;
    s32 i;
    s32 j;

    if (self->n < 15) {
        for (j = 0; j < 3; j++)
            anim_advance(&self->track[j], D_003A9E10[j], 0, 0, 0);
    } else {
        for (j = 0; j < 3; j++)
            anim_advance(&self->track[j], 1.2f, 0, 0, 0);
    }
    if (self->n < self->max && self->n < 50 && !(D_003F736C & 1)) {
        V3 r = FUN_00188d68(self);
        Bat **s;

        v3_mul(&d, &r, 45.0f);
        v3_add(&p, &self->home, &d);
        d = self->dir;
        s = slot(self->bat, self->n);
        *s = FUN_00206378(FUN_0017c778(0x2C), &p, &d);
        self->n++;
    }
    v3_zero(&p);
    v3_zero(&d);
    for (i = 0; i < self->n; i++) {
        V3 t;

        FUN_002063e8(self->bat[i], self);
        p = self->bat[i]->pos;
        set_pos(self, &p);
        v3_mul(&t, &self->bat[i]->vel, self->bat[i]->speed);
        d = t;
        v3_scale(&d, 0.016666668f);
        v3_acc(&self->bat[i]->pos, &d);
    }
    if (self->owner) {
        self->target = *(V3 *)vptr(handle_target(&self->owner), 8);
        self->target.z += vflt(handle_target(&self->owner), 0x38) * 0.5f;
    }
}
