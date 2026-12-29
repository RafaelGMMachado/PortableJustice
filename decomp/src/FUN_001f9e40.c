/* SpellBlowBackBreath: nascimento das partículas do sopro num quadro. Irmã da FUN_001fbc68 e da
 * FUN_0024a9f8. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Mat34 { f32 m[12]; } Mat34;

/* Objeto preso ao dono (carona, corda...): só o empurrão interessa aqui. */
typedef struct Ctrl {
    char p000[0x300];
    Mat34 mat;              /* 0x300 */
    char p330[0x60];
    V3 push;                /* 0x390 */
} Ctrl;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0x26];
    s32 id;                 /* 0x02C */
    char p030[0x78];
    char pool[4];           /* 0x0A8 */
    s8 fAC;                 /* 0x0AC */
    char p0AD[0x1B3];
    void **names;           /* 0x260 */
    char p264[0x178];
    s32 x3DC;               /* 0x3DC */
    char p3E0[0xBC];
    Ctrl *ctrl;             /* 0x49C */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Sheet {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Sheet;

typedef struct Breath {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Sheet *sheet;           /* 0x0C */
    Actor *owner;           /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    Actor *actor;           /* 0x30 */
    V3 org;                 /* 0x34 */
    f32 len;                /* 0x40 */
    f32 reach;              /* 0x44 */
    V3 axis;                /* 0x48 */
    V3 side;                /* 0x54 */
    V3 side2;               /* 0x60 */
    V3 up;                  /* 0x6C */
    s32 tStart;             /* 0x78 */
    s32 tAnim;              /* 0x7C */
    s32 tEnd;               /* 0x80 */
    s32 snd;                /* 0x84 */
} Breath;

extern s32 D_003F7F60;
extern s32 D_003F7368;
extern char D_006C47B0[], D_006C4808[];

extern void FUN_001f9490(Breath *, V3 *, V3 *);
extern void FUN_001f9728(Breath *, V3 *, V3 *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern f32 world_ground_height(s32, V3 *, f32);
extern void FUN_001f9a08(Actor *, V3 *, V3 *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_inc(V3 *a, V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void v3_dec(V3 *a, V3 *b)
{
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline f32 v3_dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Nível do poder: o global de teste vale só de 1 a 5. */
static inline s32 level_of(s32 l)
{
    if (D_003F7F60 >= 1 && D_003F7F60 <= 5)
        return D_003F7F60;
    return l;
}

/* sorteio de 0 a 1 com a semente do próprio poder */
static inline f32 frand(Breath *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

/* ponto ao acaso dentro da esfera de raio 1 */
static inline void sphere(V3 *out, V3 *t, Breath *self)
{
    v3_set(t, 0.0f, 0.0f, 0.0f);
    do {
        t->x = frand(self) * 2.0f - 1.0f;
        t->y = frand(self) * 2.0f - 1.0f;
        t->z = frand(self) * 2.0f - 1.0f;
    } while (v3_dot(t, t) > 1.0f);
    *out = *t;
}

void FUN_001f9e40(Breath *self)
{
    V3 vel;
    V3 pos;
    /* temporários do C++: os nomes são o deslocamento na pilha; o reuso é do original */
    V3 t20;
    V3 t30;
    V3 t40;
    V3 t50;
    V3 t60;
    V3 t70;
    s32 n;
    s32 count;
    s32 i;
    s32 j;
    f32 k;

    v3_set(&vel, 0.0f, 0.0f, 0.0f);
    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    n = (level_of(self->level) - 1) * 30 + 30;
    k = self->len * 60.0f;
    FUN_001f9490(self, &pos, &vel);
    if (self->len < 1.0f) {
        if (frand(self) < 0.3f) {
            v3_mul(&t30, &self->side, self->reach);
            v3_add(&t20, &self->org, &t30);
            pos = t20;
            v3_mul(&t50, &self->up, 0.5f - frand(self));
            v3_mul(&t40, &t50, 2.0f);
            v3_mul(&t20, &t40, k);
            v3_inc(&pos, &t20);
            FUN_001f9728(self, &pos, &vel);
            v3_mul(&t30, &self->axis, self->reach);
            v3_add(&t20, &self->org, &t30);
            pos = t20;
            v3_mul(&t40, &self->up, 0.5f - frand(self));
            v3_mul(&t30, &t40, 2.0f);
            v3_mul(&t20, &t30, k);
            v3_inc(&pos, &t20);
            FUN_001f9728(self, &pos, &vel);
            v3_mul(&t30, &self->side2, self->reach);
            v3_add(&t20, &self->org, &t30);
            pos = t20;
            v3_mul(&t40, &self->up, 0.5f - frand(self));
            v3_mul(&t30, &t40, 2.0f);
            v3_mul(&t20, &t30, k);
            v3_inc(&pos, &t20);
            FUN_001f9728(self, &pos, &vel);
        }
    }
    v3_mul(&t20, &vel, 0.3f);
    for (i = 3; i >= 0; i--) {
        pos = self->org;
        sphere(&t60, &t70, self);
        v3_mul(&t40, &t60, 4.4f);
        v3_mul(&t30, &t40, frand(self));
        v3_inc(&pos, &t30);
        if (v3_dot(&self->axis, &t30) < 0.0f) {
            v3_mul(&t40, &t30, 2.0f);
            v3_dec(&pos, &t40);
        }
        if (frand(self) < 0.4f)
            particle_add(D_006C4808, &pos, &vel, 0.0f);
        else
            particle_add(D_006C47B0, &pos, &t20, 0.0f);
    }
    count = n + (s32)(frand(self) * (self->len * 80.0f));
    for (j = 0; j < count; j++) {
        FUN_001f9490(self, &pos, &vel);
        FUN_001f9728(self, &pos, &vel);
    }
    if (!self->actor->x3DC && frand(self) < 0.03f) {
        FUN_001f9490(self, &pos, &vel);
        pos.z = world_ground_height(D_003F7368, &pos, 6.0f) + 2.0f;
        vel = self->axis;
        v3_scale(&vel, 120.0f);
        FUN_001f9a08(self->actor, &pos, &vel);
    }
}
