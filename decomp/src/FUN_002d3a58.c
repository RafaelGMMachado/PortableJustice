/* Explosão do objeto: fagulhas, marca no chão e dano em volta (nomes são hipóteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Actor {
    VEnt *vt;
    char pad4[0x28];
    char *name;         /* 0x2C */
} Actor;

typedef struct World { char pad0[0x5E8]; s32 alive; } World;

asm(".extern D_003F7368, 4");
extern u32 D_003F7278;
extern s32 D_003F7368;
extern s64 D_003F7D88;
extern void *D_003F9A88;
extern char D_006CB9F0[];

extern void FUN_001552e0(V3 *pos, f32 speed, s32 n, s32 steps, void *e, V3 *vel);
extern void FUN_00155c80(V3 *, f32, void *, void *, void *, s32);
extern f32 FUN_001b5610(s32, V3 *, f32);
extern void floor_sprite_add_rotated(V3 *, s16, s32, s32, s32, f32);
extern void FUN_00182890(V3 *, V3 *, Actor **, s32);
extern s64 actor_get_flags(void *);
extern s32 lib_strcasecmp(char *, char *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_00182110(void *);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frnd(void)
{
    return (f32)(s32)rnd() * (1.0f / 65536.0f);
}

static inline V3 *v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}

static inline V3 rnd_ball(V3 *r)
{
    v3_set(r, 0.0f, 0.0f, 0.0f);
    do {
        f32 x = frnd() * 2.0f - 1.0f;
        f32 y = frnd() * 2.0f - 1.0f;
        f32 z = frnd() * 2.0f - 1.0f;

        v3_set(r, x, y, z);
    } while (r->x * r->x + r->y * r->y + r->z * r->z > 1.0f);
    return *r;
}

static inline V3 *v3_scale(V3 *r, V3 *a, f32 s)
{
    return v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline V3 *v3_add(V3 *r, V3 *a, V3 *b)
{
    return v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline V3 *v3_sub(V3 *r, V3 *a, V3 *b)
{
    return v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline V3 *where(void *o)
{
    VEnt *e = &((Obj *)o)->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

void FUN_002d3a58(Actor *self)
{
    V3 pos;
    V3 at;
    V3 lo;
    V3 hi;
    V3 r;
    V3 ext;
    V3 one;
    V3 two;
    Actor *list[24];
    f32 speed, up;
    s32 i;
    s64 old;
    V3 *pp;
    V3 *p1;
    V3 *p2;

    pos = *where(self);
    pp = &pos;
    speed = frnd() * 2.5f + 2.5f;
    up = frnd() * 2.0f + 0.5f;
    hi = rnd_ball(&r);
    v3_set(&lo, hi.x * 8.0f, hi.y * 8.0f, hi.z * 8.0f);
    v3_add(&at, pp, &lo);
    v3_set(&lo, 0.0f, 0.0f, up);
    FUN_001552e0(&at, speed, 10, 30, D_006CB9F0, &lo);
    FUN_00155c80(&pos, 1.5f, 0, 0, 0, 0);
    if ((s32)(rnd() % 100) < 20) {
        lo = pos;
        lo.z = FUN_001b5610(D_003F7368, &pos, 5.0f);
        floor_sprite_add_rotated(&lo, rnd(), 0, 0, 0, 48.0f);
    }
    v3_set(&lo, 0.0f, 0.0f, 0.0f);
    v3_set(&hi, 0.0f, 0.0f, 0.0f);
    lo = hi = pos;
    p1 = &one;
    v3_set(p1, 1.0f, 1.0f, 1.0f);
    v3_scale(&ext, &one, 75.0f);
    v3_sub(&lo, &lo, &ext);
    p2 = &two;
    v3_set(p2, 1.0f, 1.0f, 1.0f);
    v3_scale(&ext, &two, 75.0f);
    v3_add(&hi, &hi, &ext);
    old = D_003F7D88;
    D_003F7D88 = 0x804300;
    FUN_00182890(&lo, &hi, list, 24);
    D_003F7D88 = old;
    for (i = 0; list[i] != 0; i++) {
        Actor *o = list[i];

        if (o != 0 && !(actor_get_flags(o) & 0x200)) {
            if (o == D_003F9A88)
                FUN_00163408(600.0f, 600.0f, o, self, 0, 0, 0, 0, 0);
            else if (lib_strcasecmp(self->name, o->name))
                FUN_00163408(120.0f, 120.0f, o, self, 0x10000, 0, 0, 0, 0);
        }
    }
    if (D_003F9A88 != 0)
        ((World *)D_003F9A88)->alive--;
    FUN_00182110(self);
}
