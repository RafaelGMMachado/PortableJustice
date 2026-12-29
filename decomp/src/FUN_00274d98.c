/* Escolhe o alvo do personagem entre os objetos proximos e guarda no handle (hipotese). Irma de FUN_00275258. */
#include "../include/function_names.h"
#include "../include/common.h"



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
    char pC[0x1B0 - 0xC];
    s16 kind;                   /* 0x1B0 */
    char p1B2[2];
    Handle *target;             /* 0x1B4 */
    char p1B8[0x200 - 0x1B8];
    s8 phase;                   /* 0x200 */
    char p201[3];
    Handle *other;              /* 0x204 */
    char p208[8];
    s32 since;                  /* 0x210 */
    char p214[0x24C - 0x214];
    V3 center;                  /* 0x24C */
    f32 range;                  /* 0x258 */
    char p25C[4];
} Self;

extern s32 D_003F736C;
extern s64 D_003F7D88;
extern s64 actor_get_flags(void *);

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

static inline f32 dist2d(const V3 *a, const V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;

    return x * x + y * y;
}

static inline V3 *obj_pos(void *obj, struct VEnt *vt)
{
    struct VEnt *e = &vt[1];

    return ((PosFn)e->fn)((char *)obj + e->delta);
}

static inline void drop(Self *self, s32 v)
{
    struct VEnt *e = &self->vt[49];

    ((void (*)(void *, s32))e->fn)((char *)self + e->delta, v);
}

static inline s32 rank(Self *self, Obj *other)
{
    struct VEnt *e = &self->vt[43];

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

#define SQ(x) ((x) * (x))

void Creature_v46(Self *self, s32 force)
{
    Obj *list[0xC0];
    Obj *found;
    s32 i;

    if (FUN_00276a90(self))
        return;
    if (self->kind != 20 && self->target && (actor_get_flags(self->target->obj) & 0x800000)) {
        drop(self, 0);
        return;
    }
    found = 0;
    if (self->target && rank(self, self->target->obj))
        found = self->target->obj;
    if (!((D_003F736C ^ self->phase) & 0x1F) || force) {
        f32 r;
        s32 best;
        f32 bestDist;
        V3 min;
        V3 max;

        found = 0;
        r = self->range;
        best = 0;
        v3_set(&min, obj_pos(self, self->vt)->x - r, obj_pos(self, self->vt)->y - r, obj_pos(self, self->vt)->z - r);
        v3_set(&max, obj_pos(self, self->vt)->x + r, obj_pos(self, self->vt)->y + r, obj_pos(self, self->vt)->z + r);
        {
            s64 old = D_003F7D88;

            D_003F7D88 = 0x800000;
            FUN_00182890(&min, &max, list, 0xC0);
            D_003F7D88 = old;
        }
        bestDist = *&self->range * *&self->range; /* *& reproduz a ordem das cargas */
        for (i = 0; list[i]; i++) {
            s32 n = rank(self, list[i]);

            if (n) {
                V3 pa;
                V3 pb;
                f32 d;
                s32 take;

                pa = *obj_pos(self, self->vt);
                pb = *obj_pos(list[i], list[i]->vt);
                d = dist2d(&pa, &pb);
                if (self->other && list[i] == self->other->obj)
                    n++;
                if (self->target && list[i] == self->target->obj)
                    n++;
                take = 0;
                if (best < n || (n == best && d < bestDist))
                    take = 1;
                else if (force && self->target)
                    take = self->target->obj != list[i];
                if (found && force && self->target && self->target->obj == list[i])
                    take = 0;
                if (take) {
                    f32 away = dist2d(&self->center, &pb);

                    if (D_003F736C - 480 < self->since || !(self->range * self->range < away) ||
                        !(dist2d(&pa, &self->center) < away) ||
                        !(SQ(obj_radius(list[i]) + self->reach + 60.0f) < d)) {
                        found = list[i];
                        bestDist = d;
                        best = n;
                    }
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
