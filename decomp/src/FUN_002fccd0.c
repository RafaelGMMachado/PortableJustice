/* FUN_002fccd0: inicio de um estado de ataque: anima, sorteia um ponto a frente do ator, valida no mapa
 * e vira o ator para ele. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7278, 16");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 pad; void (*fn)(); } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p6[0x53];
    s8 f59;                 /* 0x059 */
    char p5A[0x222];
    s32 f27C;               /* 0x27C */
} Actor;

typedef struct State {
    Actor *actor;           /* 0x00 */
    char p4[4];
    s32 anim;               /* 0x08 */
    s32 anim2;              /* 0x0C */
    s32 f10;                /* 0x10 */
    s32 end;                /* 0x14 */
    s32 mode;               /* 0x18 */
    void *res;              /* 0x1C */
    char p20[0x2C];
    V3 target;              /* 0x4C */
} State;

extern s32 D_003F736C;
extern const f32 D_003E94E8[];
extern struct { u32 seed; } D_003F7278;
extern char D_003F9CA8[];
extern char D_003E9490[];

extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001085f8(void *);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern f32 FUN_00142c98(s16);
extern f32 FUN_00142d50(s16);
extern s16 FUN_00142d70(f32, f32);
extern void FUN_00182c38(V3 *, V3 *, s32, s32, s8 *, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline Obj *body(Actor *a)
{
    VE *e = &a->vt[36];

    return ((Obj *(*)(void *))e->fn)((char *)a + e->d);
}

static inline Obj *part(Obj *o)
{
    VE *e = &o->vt[8];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->d);
}

static inline void *model(Obj *o)
{
    VE *e = &o->vt[11];

    return ((void *(*)(void *))e->fn)((char *)o + e->d);
}

static inline V3 *position(Actor *a)
{
    VE *e = &a->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)a + e->d);
}

static inline void turn(Actor *a, s16 ang)
{
    VE *e = &a->vt[4];

    ((void (*)(void *, s16))e->fn)((char *)a + e->d, ang);
}

static inline f32 rndf(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * (1.0f / 65536.0f);
}

void TheKeyStateMakePortal_v1(State *self)
{
    V3 p;
    V3 t;
    V3 dir;
    s8 ok[16];

    self->res = lump_get_entry(D_003F9CA8, D_003E9490, 1);
    self->end = D_003F736C + FUN_001085f8(self->res);
    FUN_00106938(model(part(body(self->actor))), self->res, 0, 0.1f, 0.1f);
    self->anim = FUN_00108660(self->res, 3, 1.4f);
    self->actor->f27C = 1;
    self->f10 = 0;
    self->anim2 = FUN_00108660(self->res, 3, D_003E94E8[0]);
    {
        V3 *pos = position(self->actor);
        f32 r = rndf() * 120.0f + 120.0f;
        Actor *a = self->actor;
        f32 c = FUN_00142c98(a->yaw);
        f32 s = FUN_00142d50(a->yaw);

        v3_set(&dir, c, s, 0.0f);
        v3_mul(&t, &dir, r);
        v3_sum(&p, pos, &t);
    }
    if (self->mode == 0) {
        v3_set(&t, 4.0f, -1152.0f, dir.z);
        p = t;
    } else {
        FUN_00182c38(&t, &p, 0xC, 0x3C, ok, 0);
        p = t;
        if (!ok[0]) {
            FUN_00182c38(&t, &p, 0xC8, 0x3C, ok, 0);
            if (ok[0]) {
                V3 d;

                p = t;
                v3_dif(&d, &p, position(self->actor));
                turn(self->actor, FUN_00142d70(d.y, d.x));
            } else {
                self->actor->f59 = 0;
            }
        }
    }
    self->target = p;
}
