/* FUN_0027b320: move um projetil, trata o choque com o chao e procura colisao
 * com os objetos ao redor. Retorna 1 (bateu no chao) | 2 (acertou alguem). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { s32 a, b; } V2;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

extern struct { void *world; } D_003F7368;
extern u64 D_003F7D88;

extern f32 world_ground_height(void *, V3 *, f32);
extern void FUN_00182890(V3 *, V3 *, Obj **, s32);
extern u32 actor_get_flags(Obj *);
extern s32 FUN_00185af8(Obj *, Obj *, V2 *);
extern s32 FUN_001856a0(Obj *, Obj *, V2 *);

static inline V3 *vpos(Obj *o)
{
    VEnt *e = &o->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 radius(Obj *o)
{
    VEnt *e = &o->vt[5];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 height(Obj *o)
{
    VEnt *e = &o->vt[7];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void set_pos(Obj *o, V3 *p)
{
    VEnt *e = &o->vt[2];

    ((void (*)(void *, V3 *))e->fn)((char *)o + e->delta, p);
}

static inline void notify(Obj *o, s32 what, Obj *other)
{
    VEnt *e = &o->vt[26];

    ((void (*)(void *, s32, Obj *))e->fn)((char *)o + e->delta, what, other);
}

static inline s32 ignores(Obj *o, Obj *other)
{
    VEnt *e = &o->vt[25];

    return ((s32 (*)(void *, Obj *))e->fn)((char *)o + e->delta, other);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline s32 below(f32 z, f32 ground)
{
    return z < ground;
}

static inline s32 above(f32 z, f32 ground)
{
    return ground <= z;
}

s32 FUN_0027b320(Obj *self, V3 *vel, Obj *owner, TargetMask mask)
{
    V3 v = *vel;
    V3 p;
    s32 result = 0;
    s32 i;
    V3 *pv = &v;

    v3_mul(&p, &v, 0.016666668f);
    v = p;
    {
        VEnt *e = &self->vt[2];
        void *thisp = (char *)self + e->delta;

        v3_add(&p, vpos(self), &v);
        ((void (*)(void *, V3 *))e->fn)(thisp, &p);
    }
    {
        f32 ground;

        p = *vpos(self);
        ground = world_ground_height(D_003F7368.world, &p, radius(self));
        if (below(vpos(self)->z, ground)) {
            V3 best;
            f32 f;

            notify(self, 1, 0);
            result = 1;
            v3_set(&best, 0.0f, 0.0f, 0.0f);
            for (f = 0.1f; f < 2.0f; f += 0.1f) {
                V3 step;
                V3 q;

                v3_mul(&step, pv, f);
                v3_sub(&q, vpos(self), &step);
                best = q;
                if (above(best.z, world_ground_height(D_003F7368.world, &best, radius(self))))
                    break;
            }
            set_pos(self, &best);
        }
    }
    {
        V3 hi;
        Obj *list[256];
        u64 old;

        v3_set(&p, vpos(self)->x - radius(self), vpos(self)->y - radius(self), vpos(self)->z - height(self));
        v3_set(&hi, vpos(self)->x + radius(self), vpos(self)->y + radius(self), vpos(self)->z + height(self));
        old = D_003F7D88;
        { u64 bits = 0x4200; D_003F7D88 = (u64)mask | bits; }
        FUN_00182890(&p, &hi, list, 256);
        D_003F7D88 = old;
        for (i = 0; list[i] != 0; i++) {
            Obj *o = list[i];
            V2 info;

            if (o == self)
                continue;
            if (o == owner)
                continue;
            if (ignores(o, self))
                continue;
            if (ignores(self, o))
                continue;
            if (vpos(self)->z < vpos(o)->z - radius(self))
                continue;
            if (vpos(self)->z > vpos(o)->z + height(o) + radius(self))
                continue;
            if (actor_get_flags(o) & 0x2000) {
                info.a = 0;
                info.b = 0;
                if (FUN_00185af8(self, o, &info)) {
                    result |= 2;
                    notify(self, 2, o);
                }
            } else {
                info.a = 0;
                info.b = 0;
                if (FUN_001856a0(self, o, &info)) {
                    result |= 2;
                    notify(self, 2, o);
                }
            }
        }
    }
    return result;
}
