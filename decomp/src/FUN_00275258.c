/* FUN_00275258: escolhe o alvo do personagem entre os objetos proximos e guarda no handle (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F736C, 4");

typedef struct V3 { f32 x, y, z; } V3;

struct VEnt {
    s16 delta;
    s16 index;
    void (*fn)(void);
};

typedef struct Obj {
    struct VEnt *vt;
    char p4[0x20 - 4];
    char node[4];               /* 0x020 */
} Obj;

typedef V3 *(*PosFn)(void *self);
typedef s32 (*RankFn)(void *self, Obj *other);
typedef f32 (*RadiusFn)(void *self);

typedef struct Handle {
    char p0[0xC];
    Obj *obj;                   /* 0x00C */
} Handle;

typedef struct Self {
    struct VEnt *vt;            /* 0x000 */
    char p4[4];
    f32 reach;                  /* 0x008 */
    char pC[0x1B8 - 0xC];
    Handle *target;             /* 0x1B8 */
    char p1BC[0x200 - 0x1BC];
    s8 phase;                   /* 0x200 */
    char p201[0x24C - 0x201];
    V3 center;                  /* 0x24C */
    f32 range;                  /* 0x258 */
} Self;

extern s32 D_003F736C;

extern s32 FUN_00276a90(Self *self);
extern void FUN_00182890(V3 *min, V3 *max, Obj **list, s32 n);
extern void list_free_all(Handle **h);
extern void FUN_00174bc8(Handle **h, void *node, Obj *obj);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 dist2(const V3 *a, const V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline V3 *obj_pos(void *obj, struct VEnt *vt)
{
    struct VEnt *e = &vt[1];

    return ((PosFn)e->fn)((char *)obj + e->delta);
}

static inline s32 rank(Self *self, Obj *other)
{
    struct VEnt *e = &self->vt[45];

    return ((RankFn)e->fn)((char *)self + e->delta, other);
}

static inline s32 better(s32 n, s32 best, f32 d, f32 bd)
{
    s32 r = 0;

    if (best < n || (n == best && d < bd))
        r = 1;
    return r;
}

static inline f32 obj_radius(Obj *obj)
{
    struct VEnt *e = &obj->vt[5];

    return ((RadiusFn)e->fn)((char *)obj + e->delta);
}

void Creature_v47(Self *self)
{
    V3 a;
    V3 b;
    Obj *list[0x80];
    V3 max;
    Obj *found;
    s32 best;
    s32 i;
    f32 bestDist;

    if (FUN_00276a90(self))
        return;
    found = 0;
    if (self->target && rank(self, self->target->obj)) {
        f32 outside;
        f32 moved;

        found = self->target->obj;
        a = *obj_pos(self, self->vt);
        b = *obj_pos(found, found->vt);
        moved = dist2(&b, &a);
        outside = dist2(&self->center, &b);
        if (self->range * self->range < outside) {
            if (dist2(&a, &self->center) < outside) {
                if (obj_radius(found) + self->reach + 50.0f < moved)
                    found = 0;
            }
        }
    }
    if (!found || !((D_003F736C ^ self->phase) & 0x1F)) {
        f32 k = self->range * 0.707f;

        best = 0;
        v3_set(&a, self->center.x - k, self->center.y - k, self->center.z - k);
        v3_set(&max, self->center.x + k, self->center.y + k, self->center.z + k);
        FUN_00182890(&a, &max, list, 0x80);
        bestDist = self->range * self->range;
        for (i = 0; list[i]; i++) {
            s32 n = rank(self, list[i]);

            if (n) {
                V3 pa;
                V3 pb;
                f32 d;

                pa = *obj_pos(self, self->vt);
                pb = *obj_pos(list[i], list[i]->vt);
                d = dist2(&pa, &pb);
                if (d < bestDist)
                    n++;
                if (self->target && list[i] == self->target->obj)
                    n++;
                if (better(n, best, d, bestDist)) {
                    bestDist = d;
                    found = list[i];
                    best = n;
                }
            }
        }
    }
    if (!found || (self->target && self->target->obj != found)) {
        list_free_all(&self->target);
        self->target = 0;
    }
    if (found && !self->target)
        FUN_00174bc8(&self->target, found->node, found);
}
