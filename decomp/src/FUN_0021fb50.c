/* FUN_0021fb50 (SpellFireBlast): move o fogo da rajada (t de 0 a 1) e solta as partículas em volta: uma bola nos
   níveis baixos, duas em espiral do nível 4 em diante. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **bank;            /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

/* luz ligada na grade do cenário */
typedef struct Light {
    struct Light *next;     /* 0x00 */
    struct Light *prev;     /* 0x04 */
    u8 b8, b9;              /* 0x08 */
    s16 r0, g0, b0, a0;     /* 0x0A */
    s16 r1, g1, b1, a1;     /* 0x12 */
    char p1A[2];
    f32 rad0, inv0;         /* 0x1C */
    f32 rad1, inv1;         /* 0x24 */
    f32 f2C;                /* 0x2C */
    V3 pos;                 /* 0x30 */
} Light;

/* SpellFireBlast (nome do RTTI) */
typedef struct FireBlast {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    s32 f14;
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    VE *vt;                 /* 0x2C */
    s32 phase;              /* 0x30: 0 carga, 1 rajada */
    s32 time;               /* 0x34 */
    s32 end;                /* 0x38 */
    s32 charge;             /* 0x3C: quadros de carga */
    s32 yaw;                /* 0x40 */
    V3 dir;                 /* 0x44 */
    V3 handL;               /* 0x50 */
    V3 handR;               /* 0x5C */
    V3 a;                   /* 0x68 */
    V3 b;                   /* 0x74 */
    Light light;            /* 0x80 */
} FireBlast;

typedef struct Forced { s32 n; } Forced;

extern Forced D_003F7F60;
extern s32 D_003F736C;
extern V3 D_004D5838;
extern char D_006C5958[];
extern char D_006C59B0[];

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

/* o nível forçado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(FireBlast *self)
{
    s32 n = self->level;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

/* sorteio do próprio objeto (LCG), 0 a 65535 */
static inline u32 rnd(FireBlast *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return self->seed >> 16;
}
static inline f32 rndf(FireBlast *self) { return (f32)(s32)rnd(self) * 0.0000152587890625f; }

static inline f32 rnd1(FireBlast *self) { return rndf(self) * 2.0f - 1.0f; }

/* ponto sorteado dentro da esfera de raio 1 */
static inline void rnd_ball(FireBlast *self, V3 *out, V3 *r)
{
    r->x = 0.0f;
    r->y = 0.0f;
    r->z = 0.0f;
    do {
        r->x = rnd1(self);
        r->y = rnd1(self);
        r->z = rnd1(self);
    } while (r->x * r->x + r->y * r->y + r->z * r->z > 1.0f);
    *out = *r;
}

/* Uma variável por vaga da pilha (o deslocamento está no nome): os temporários do C++ se revezam nelas. */
void FUN_0021fb50(FireBlast *self, f32 t)
{
    V3 fwd;
    V3 spin;
    V3 v20;
    V3 v30;
    V3 v40;
    V3 v50;
    V3 v60;
    V3 v70;
    V3 v80;
    V3 v90;
    V3 vA0;
    V3 vB0;
    V3 vC0;
    s32 i;

    if (get_level(self) < 4) {
        f32 rad;

        v3_mul(&fwd, &self->dir, t * 400.0f);
        v3_set(&spin, FUN_00142c98(D_003F736C * 3000) * 8.0f, FUN_00142d50(D_003F736C * 3000) * 8.0f, 0.0f);
        v3_add(&v30, &self->handL, &spin);
        v3_add(&v20, &v30, &fwd);
        self->b = v20;
        self->a = self->b;
        rad = (f32)get_level(self) + 2.0f;
        for (i = 0; i < 20; i++) {
            rnd_ball(self, &v50, &v60);
            v3_mul(&v40, &v50, 15.0f);
            v3_mul(&v60, &self->dir, 15.0f);
            v3_sub(&v20, &v40, &v60);
            rnd_ball(self, &v70, &v80);
            v3_mul(&v50, &v70, rad);
            v3_add(&v40, &self->a, &v50);
            rnd_ball(self, &v70, &v90);
            v3_mul(&v60, &v70, rad);
            v3_add(&v50, &self->a, &v60);
            particle_add(D_006C5958, &v40, &D_004D5838, 0.0f);
            particle_add(D_006C59B0, &v50, &v20, 0.0f);
        }
    } else {
        v3_mul(&fwd, &self->dir, t * 500.0f);
        v3_set(&spin, FUN_00142c98(D_003F736C * 4000) * 10.0f, FUN_00142d50(D_003F736C * 4000) * 10.0f, 0.0f);
        v3_add(&v30, &self->handL, &spin);
        v3_add(&v20, &v30, &fwd);
        self->a = v20;
        v3_sub(&v30, &self->handR, &spin);
        v3_add(&v20, &v30, &fwd);
        self->b = v20;
        for (i = 0; i < 20; i++) {
            rnd_ball(self, &v40, &v50);
            v3_mul(&v30, &v40, 5.0f);
            v3_add(&v20, &self->a, &v30);
            rnd_ball(self, &v50, &v60);
            v3_mul(&v40, &v50, 5.0f);
            v3_add(&v30, &self->a, &v40);
            rnd_ball(self, &v60, &v70);
            v3_mul(&v50, &v60, 5.0f);
            v3_add(&v40, &self->b, &v50);
            rnd_ball(self, &v70, &vA0);
            v3_mul(&v60, &v70, 5.0f);
            v3_add(&v50, &self->b, &v60);
            rnd_ball(self, &v80, &vB0);
            v3_mul(&v70, &v80, 10.0f);
            v3_add(&v60, &v70, &spin);
            rnd_ball(self, &v90, &vC0);
            v3_mul(&v80, &v90, 10.0f);
            v3_sub(&v70, &v80, &spin);
            particle_add(D_006C5958, &v20, &D_004D5838, 0.0f);
            particle_add(D_006C59B0, &v30, &v60, 0.0f);
            particle_add(D_006C5958, &v40, &D_004D5838, 0.0f);
            particle_add(D_006C59B0, &v50, &v70, 0.0f);
        }
    }
}
