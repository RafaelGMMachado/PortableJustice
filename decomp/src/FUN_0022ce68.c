/* FUN_0022ce68 (BarrierWall): construtor: uma parede da jaula, com posicao, rumo, tamanho, vida e duracao.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8DD0, 4");
asm(".extern D_003F8DD4, 4");
asm(".extern D_003F8DDC, 4");
asm(".extern D_003F8DE0, 4");
asm(".extern D_003F8DE4, 4");

#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Actor {
    char p000[0x260];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 player;             /* 0x368 */
} Actor;

typedef struct Wall {
    char *vt;               /* 0x00 */
    s16 yaw;                /* 0x04 */
    f32 radius;             /* 0x08 */
    f32 height;             /* 0x0C */
    char p10[8];
    f32 hx, hy;             /* 0x18 */
    char p20[0x48];
    s32 start;              /* 0x68 */
    s32 time;               /* 0x6C */
    f32 health;             /* 0x70 */
    V3 normal;              /* 0x74 */
    s32 player;             /* 0x80 */
} Wall;

typedef struct S32Ref { s32 v; } S32Ref;

extern char D_003BA8D0[];
extern S32Ref D_003F736C;
extern s32 D_003F8DD0;
extern s32 D_003F8DD4;
extern char *D_003F8DDC;
extern S32Ref D_003F8DE0;
extern s32 D_003F8DE4;

extern void Barrier_construct(Wall *, s32, BYREF(V3), s32);
extern void GameObject_v4(Wall *, s16);
extern void GameObject_v6(Wall *, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00195fe8(void *);
extern void FUN_00181ce8(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001a36b8(s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline void v3_cross(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

/* raiz inversa aproximada pelos bits do float */
static inline f32 rsqrt(f32 x)
{
    union { f32 f; u32 u; s32 i; } a;

    a.f = x;
    a.i = lib_fixunssfsi((f32)a.u * -0.5f + 1.5973587e9f);
    return a.f;
}

static inline V3 v3_unit(V3 *v)
{
    f32 s = rsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    return *v;
}

Wall *BarrierWall_construct(Wall *self, Actor *o, BYREF_PARAM(V3, pos), s16 yaw, f32 len, f32 height, u16 time, f32 health, s32 a8, s32 a9)
{ BYREF_LOCAL(V3, pos)
    V3 d;
    V3 t;
    V3 n;

    Barrier_construct(self, a8, BYREF_ARG(pos), a9);
    self->vt = D_003BA8D0;
    self->start = D_003F736C.v;
    self->time = time;
    self->health = health;
    v3_zero(&self->normal);
    if (o->player == 0) {
        self->player = 0;
        D_003F8DD0 = D_003F736C.v;
    } else if (o->player == 1) {
        self->player = 1;
        D_003F8DD4 = D_003F736C.v;
    }
    GameObject_v4(self, yaw);
    self->height = height;
    GameObject_v6(self, len * 0.5f);
    self->hx = 6.0f;
    self->hy = self->radius;
    FUN_00188fd0(self, actor_get_flags(self) | (((s64)0x8200 << 26) | 0x2000));
    FUN_00195fe8(self);
    FUN_00181ce8(self);
    {
        f32 k = self->radius * -2.0f;
        f32 c = FUN_00142c98(self->yaw);

        v3_set(&t, c, FUN_00142d50(self->yaw), 0.0f);
        v3_mul(&d, &t, k);
    }
    v3_set(&t, 0.0f, 0.0f, self->height);
    v3_cross(&n, &d, &t);
    self->normal = n;
    n = v3_unit(&self->normal);
    D_003F8DE0.v++;
    if (D_003F8DE0.v == 1 || D_003F8DE0.v == 5) {
        D_003F8DE4 = FUN_001a43f8(lump_get_entry(o->names[0], D_003F8DDC, 1), self, 1.0f);
        FUN_001a36b8(D_003F8DE4);
    }
    return self;
}
