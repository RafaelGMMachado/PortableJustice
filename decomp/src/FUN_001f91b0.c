/* SpellBlowBackBreath: refaz o cone do sopro (eixo, as duas laterais e a normal) a partir do rumo do dono e
 * devolve quanto da abertura já passou (0 a 1). Nomes são hipóteses. */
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

extern s32 D_003F736C;
extern s32 D_003F7F60;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_001f48e0(V3 *, V3 *, V3 *, f32);
extern s32 lib_fixunssfsi(f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline V3 v3_normalize(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    return *v;
}

/* Nível do poder: o global de teste vale só de 1 a 5. */
static inline s32 level_of(s32 l)
{
    if (D_003F7F60 >= 1 && D_003F7F60 <= 5)
        return D_003F7F60;
    return l;
}

static inline void v3_cross(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

f32 SpellBlowBackBreath_v7(Breath *self, V3 *org, V3 *axis, V3 *side, V3 *side2)
{
    V3 t;
    f32 k;

    {
        s32 t = D_003F736C - self->tStart;

        if (D_003F736C < self->tEnd)
            k = (f32)t / (f32)(self->tEnd - self->tStart);
        else
            k = 1.0f;
    }
    self->reach = k * ((f32)(level_of(self->level) - 1) * 60.0f + 140.0f);
    {
        Actor *o = self->owner;
        f32 s = FUN_00142c98(o->yaw);

        v3_set(&t, s, FUN_00142d50(o->yaw), 0.0f);
    }
    *axis = t;
    FUN_001f48e0(axis, side, side2, (f32)level_of(self->level) * 6.0f + 50.0f - 1.0f);
    self->up.x = 0.0f;
    self->up.y = 0.0f;
    self->up.z = 1.0f;
    v3_cross(&t, &self->side, &self->axis);
    self->up = t;
    t = v3_normalize(&self->up);
    return k;
}
