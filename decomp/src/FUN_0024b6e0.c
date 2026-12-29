/*
 * FUN_0024b6e0: makes a random number of calls to FUN_001509a0 (effect 0xA) at random points
 * around an actor. Flag 0x2000 picks the point inside the actor's rotated box; otherwise it
 * is a jitter proportional to the actor's size. Names and types are hypotheses.
 * Sister function: FUN_0024b6e0.
 */
#include "../include/function_names.h"
typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef int s64 __attribute__((mode(DI))); /* 64 bits on the EE and on the host */

/* g++ 2.95 virtual table entry: { delta, index, function }. */
struct VEnt { s16 delta; s16 index; void *fn; };

typedef struct { f32 x, y; } V2;
typedef struct { f32 x, y, z; } V3;

typedef struct Actor {
    /* 0x00 */ struct VEnt *vt;
    /* 0x04 */ char pad04[0x11 - 0x04];
    /* 0x11 */ u8 height;
    /* 0x12 */ char pad12[0x18 - 0x12];
    /* 0x18 */ V2 half;
    /* 0x20 */ char pad20[0x2C - 0x20];
    /* 0x2C */ s32 id;
} Actor;

typedef struct Sub {
    char pad[0x48];
    u8 character;
} Sub;

typedef struct Data {
    /* 0x000 */ char pad000[0x308];
    /* 0x308 */ Sub power;
} Data;

typedef struct Obj {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ u32 seed;
    /* 0x08 */ s32 rank;
    /* 0x0C */ Data *data;
    /* 0x10 */ void *other;
} Obj;

typedef struct {
    /* 0x00 */ V2 center;
    /* 0x08 */ V2 half;
    /* 0x10 */ V2 side;
    /* 0x18 */ V2 dir;
    /* 0x20 */ f32 radius;
} Box; /* side = (-sin, cos), dir = (cos, sin) */

/* A struct member, not a plain scalar: the store to Obj.seed must stay before the load. */
extern struct { s32 n; } D_003F7F60;
extern char *D_003A9DE8[];
extern char D_003D8E50[];
extern char D_003E0930[];

extern s64 actor_get_flags(Actor *);
extern void debug_print(s32, char *, ...);
extern f32 FUN_0019f790(Obj *);
extern f32 FUN_001ac028(u8, u8, Sub *, char *, char *);
extern s32 FUN_00163408(f32, f32, Actor *, void *, u32, s32, f32 *, s32 *, V3 *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_001509a0(u32, V3 *, V3 *);

static inline V3 *actor_pos(Actor *a)
{
    struct VEnt *e = &a->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)a + e->delta);
}

static inline s32 actor_angle(Actor *a)
{
    struct VEnt *e = &a->vt[3];
    return ((s32 (*)(void *))e->fn)((char *)a + e->delta);
}

static inline f32 actor_size(Actor *a)
{
    struct VEnt *e = &a->vt[5];
    return ((f32 (*)(void *))e->fn)((char *)a + e->delta);
}

/* Global level 1..5 overrides the object's own rank. */
static inline s32 get_rank(Obj *o)
{
    s32 v = D_003F7F60.n;
    u32 lim = 4;
    s32 alt = o->rank;
    if ((u32)(v - 1) > lim)
        v = alt;
    return v;
}

static inline f32 frand(Obj *o)
{
    o->seed = o->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(o->seed >> 16) * 1.52587890625e-05f;
}

static inline u32 irand(Obj *o)
{
    o->seed = o->seed * 0x19660D + 0x3C6EF35F;
    return o->seed >> 16;
}

static inline void v2_set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}

static inline void v2_init(V2 *v, const f32 *x, const f32 *y)
{
    v2_set(v, *x, *y);
}

static inline void v2_scale(V2 *r, const V2 *a, f32 s)
{
    v2_set(r, a->x * s, a->y * s);
}

static inline void v2_add(V2 *r, const V2 *a, const V2 *b)
{
    v2_set(r, a->x + b->x, a->y + b->y);
}

static inline void fswap(f32 *a, f32 *b)
{
    f32 t = *a;
    *a = *b;
    *b = t;
}

static inline void box_init(Box *box, const V2 *center, const V2 *half, f32 radius, s32 angle, V2 *t)
{
    f32 c;
    f32 s;

    box->center = *center;
    box->half = *half;
    box->radius = radius;
    c = FUN_00142c98(angle);
    s = FUN_00142d50(angle);
    v2_set(t, -s, c);
    box->side = *t;
    v2_set(t, c, s);
    box->dir = *t;
}

void SpellSGColdBreath_v7(Obj *self, s32 unused, Actor *actor)
{
    s32 count;
    s32 i;
    f32 radius;

    if (actor_get_flags(actor) & 0x100000)
        return;
    debug_print(0x800000, D_003E0930, actor, actor->id);
    radius = FUN_0019f790(self);
    {
    Sub *pw = &self->data->power;
    FUN_00163408((1.0f - FUN_001ac028(0, pw->character, pw, D_003D8E50, D_003A9DE8[(u8)get_rank(self)])) * radius,
                 radius,
                 actor,
                 self->other,
                 0x220,
                 0,
                 0,
                 0,
                 0);
    }
    count = irand(self);
    count %= (s32)(f32)get_rank(self) + 2;
    for (i = 0; i < count; i++) {
        V3 pos = *actor_pos(actor);
        /* The zero vector shares the stack slot of the box. */
        union {
            Box box;
            V3 zero;
        } s;
        V2 tmp;
        V2 t;
        V2 u;
        V2 v;

        pos.z += actor->height * 0.5f * frand(self);
        if (!(actor_get_flags(actor) & 0x2000)) {
            pos.x += frand(self) * actor_size(actor) * 0.5f - actor_size(actor) * 0.25f;
            pos.y += frand(self) * actor_size(actor) * 0.5f - actor_size(actor) * 0.25f;
        } else {
            f32 a;
            f32 b;

            v2_init(&tmp, &actor_pos(actor)->x, &actor_pos(actor)->y);
            box_init(&s.box, &tmp, &actor->half, actor_size(actor), actor_angle(actor), &t);
            a = 2.0f * (frand(self) - 0.5f);
            b = frand(self);
            if (b < 0.5f)
                b = -0.9f;
            else
                b = 0.9f;
            if (s.box.half.x < s.box.half.y)
                fswap(&a, &b);
            if (irand(self) > 0xC000)
                fswap(&a, &b);
            v2_scale(&u, &s.box.side, a * s.box.half.x);
            v2_scale(&v, &s.box.dir, b * s.box.half.y);
            v2_add(&tmp, &u, &v);
            pos.x += tmp.x;
            pos.y += tmp.y;
        }
        s.zero.x = 0.0f;
        s.zero.y = 0.0f;
        s.zero.z = 0.0f;
        FUN_001509a0(0xA, &pos, &s.zero);
    }
}
