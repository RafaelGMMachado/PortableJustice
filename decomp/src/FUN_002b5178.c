#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

typedef struct {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct {
    VEntry *vt;
    s16 angle;
    char p0[0x52];
    s32 active;
} Obj;

typedef f32 (*RadiusFn)(void *);
typedef V3 *(*PosFn)(void *);

extern f32 FUN_00142c98(s16);
extern f32 FUN_00142d50(s16);
extern f32 FUN_00188c88(Obj *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern char D_006CB510[];

static inline f32 radius(Obj *o) {
    VEntry *e = (VEntry *)((char *)o->vt + 0x28);
    return ((RadiusFn)e->f)((char *)o + e->d);
}

static inline V3 *get_pos(Obj *o) {
    VEntry *e = (VEntry *)((char *)o->vt + 8);
    return ((PosFn)e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scaled(V3 *out, V3 *v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void v3_mul(V3 *out, f32 s, V3 v) {
    out->x = v.x * s;
    out->y = v.y * s;
    out->z = v.z * s;
}

static inline void v3_add(V3 *out, V3 *a, V3 *b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void scatter(V3 *out, V3 *mid, V3 *base, V3 *a, V3 *b, Obj *o) {
    V3 off;

    v3_mul(&off, 2.0f * FUN_00188c88(o) + -1.0f, *a);
    v3_add(mid, base, &off);
    {
        V3 off2;

        v3_mul(&off2, 2.0f * FUN_00188c88(o) + -1.0f, *b);
        v3_add(out, mid, &off2);
    }
}

void PoisonChamber_v23(Obj *self) {
    V3 fwd;
    V3 side;
    V3 base;
    V3 at;
    V3 vel;
    s32 i;

    i = 49;
    if (self->active) {
        {
            f32 r = radius(self);

            v3_set(&side, FUN_00142c98(self->angle), FUN_00142d50(self->angle), 0.0f);
            v3_scaled(&fwd, &side, r);
        }
        {
            f32 r = radius(self);

            v3_set(&base, FUN_00142d50(self->angle), -FUN_00142c98(self->angle), 0.0f);
            v3_scaled(&side, &base, r);
        }
        base = *get_pos(self);
        base.z += 36.0f;
        do {
            scatter(&at, &vel, &base, &fwd, &side, self);
            {
                f32 s = FUN_00188c88(self) * 10.0f + 10.0f;
                V3 up;

                v3_set(&up, 0.0f, 0.0f, 1.0f);
                v3_scaled(&vel, &up, s);
            }
            particle_add(D_006CB510, &at, &vel, 0.0f);
        } while (--i >= 0);
    }
}
