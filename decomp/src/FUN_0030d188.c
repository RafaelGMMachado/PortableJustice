/* Aplica um efeito (FUN_00163408) nos jogadores dentro do alcance e do cone. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*fn)(void *);
} VEnt;

typedef struct VEntS {
    s16 d;
    s16 pad;
    s32 (*fn)(void *);
} VEntS;

typedef struct Obj {
    VEnt *vt;
} Obj;

struct Tab { char p0[0x6C]; Obj *f6C; char p70[0x48]; };   /* 0xB8 por jogador */

extern float sqrtf(float);
extern s64 actor_get_flags(void *);
extern s16 FUN_00142d70(f32, f32);
#ifdef __mips__
extern void FUN_00163408(void *, void *, f32, f32, s32, s32, s32, s32, s32);
#else
extern void FUN_00163408(f32, f32, void *, void *, s32, s32, s32, s32, s32);
#endif
extern struct Tab D_006C2D60[];

static inline V3 *get_pos(Obj *o)
{
    VEnt *e = &o->vt[1];

    return (V3 *)e->fn((char *)o + e->d);
}

static inline s32 get_facing(Obj *o)
{
    VEntS *e = (VEntS *)&o->vt[3];

    return e->fn((char *)o + e->d);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

void FUN_0030d188(Obj *self, s32 kind, f32 minDist, f32 maxDist, f32 maxZ, f32 maxAng, f32 power)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        Obj *o = D_006C2D60[i].f6C;
        V3 d;
        V3 *p;
        V3 *q;
        f32 dist;
        f32 dz;
        f32 dy;
        s32 diff;

        if (actor_get_flags(o) & 0x800000)
            continue;
        p = get_pos(o);
        q = get_pos(self);
        v3_sub(&d, p, q);
        dist = sqrtf(d.x * d.x + d.y * d.y);
        p = get_pos(o);
        q = get_pos(self);
        dz = p->z;
        dz -= q->z;
        if (dist < minDist)
            continue;
        if (maxDist < dist)
            continue;
        if (maxZ <= dz)
            continue;
        p = get_pos(o);
        q = get_pos(self);
        dy = p->y - q->y;
        p = get_pos(o);
        q = get_pos(self);
        diff = (s16)(FUN_00142d70(dy, p->x - q->x) - get_facing(self));
        diff = __builtin_abs(diff);
        if (maxAng < (f32)diff * 0.005493248f)
            continue;
#ifdef __mips__
        FUN_00163408(o, self, power, power, kind, 0, 0, 0, 0);
#else
        FUN_00163408(power, power, o, self, kind, 0, 0, 0, 0);
#endif
    }
}
