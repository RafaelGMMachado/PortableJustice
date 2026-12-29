#include "../include/common.h"

/* IA de volta ao posto: perto de casa encerra a volta; no caminho, empurra o personagem que estiver colado. */

typedef struct { f32 x, y; } V2;
typedef struct { f32 x, y, z; } V3;
typedef struct { V2 p; f32 r; } Circle;

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Self {
    VEnt *vt;                /* 0x000 */
    char pad004[0x510];
    s32 mode;                /* 0x514 */
    char pad518[0x50];
    V2 home;                 /* 0x568 */
} Self;

extern Obj *D_006C2DCC[];
extern Obj *D_006C2E84[];

extern void FUN_002cb4d0(Self *);
extern void FUN_002d1190(Self *);
extern void FUN_002cb640(Self *, V2 *, f32);
extern void FUN_002cdad8(Self *, s32);
extern void FUN_002d0d28(Self *);
extern f32 FUN_002ca018(Self *, s32);
extern s32 FUN_00144a68(Circle *, Circle *, V2 *);
extern void FUN_00186828(Obj *, V3 *, s32, s32, s32, s32);

static inline V3 *pos(void *a)
{
    VEnt *e = &((Obj *)a)->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)a + e->delta);
}

static inline f32 radius(void *a)
{
    VEnt *e = &((Obj *)a)->vt[5];

    return ((f32 (*)(void *))e->fn)((char *)a + e->delta);
}

static inline void *vptr(void *a, s32 n)
{
    VEnt *e = &((Obj *)a)->vt[n];

    return ((void *(*)(void *))e->fn)((char *)a + e->delta);
}

static inline s32 vint(void *a, s32 n)
{
    VEnt *e = &((Obj *)a)->vt[n];

    return ((s32 (*)(void *))e->fn)((char *)a + e->delta);
}

static inline f32 v2_distsq(const V3 *a, const V2 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return dx * dx + dy * dy;
}

static inline void v2set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void FUN_002d0de0(Self *self, s32 moving)
{
    f32 limit = 1024.0f;
    f32 d2 = v2_distsq(pos(self), &self->home);

    if (self->mode == 1) {
        if (moving) {
            if (d2 < limit)
                goto finish;
            FUN_002cb4d0(self);
            FUN_002cb640(self, &self->home, 12.0f);
        } else if (d2 < limit) {
            FUN_002cb4d0(self);
            FUN_002d1190(self);
        } else {
            FUN_002cb4d0(self);
            FUN_002cb640(self, &self->home, 12.0f);
        }
    } else if (moving) {
        if ((vint(vptr(vptr(self, 36), 9), 10) & 0x100) || self->mode > 0x78) {
        finish:
            FUN_002cb4d0(self);
            FUN_002cdad8(self, 1);
        }
    } else {
        Obj *near;
        f32 best;
        f32 other;

        if (vint(vptr(vptr(self, 36), 9), 10) & 0x100) {
            FUN_002d1190(self);
        } else if (d2 < limit) {
            FUN_002cb4d0(self);
            FUN_002d1190(self);
        } else {
            FUN_002d0d28(self);
        }
        best = FUN_002ca018(self, 0);
        other = FUN_002ca018(self, 1);
        if (best < other) {
            near = D_006C2DCC[0];
        } else {
            best = other;
            near = D_006C2E84[0];
        }
        if (near != 0 && best < radius(self) * 2.5f) {
            V2 hit;
            Circle ca;
            V2 pa __attribute__((aligned(16)));
            Circle cb __attribute__((aligned(16)));
            V2 pb __attribute__((aligned(16)));
            f32 r;

            hit.x = 0.0f;
            hit.y = 0.0f;
            v2set(&pa, pos(near)->x, pos(near)->y);
            r = 2.0f * radius(near);
            ca.p = pa;
            ca.r = r;
            v2set(&pb, pos(self)->x, pos(self)->y);
            r = radius(self);
            cb.p = pb;
            cb.r = r;
            if (FUN_00144a68(&ca, &cb, &hit)) {
                V3 push;
                V3 t;

                v3set(&t, hit.x, hit.y, 0.0f);
                v3set(&push, t.x * 60.0f, t.y * 60.0f, t.z);
                FUN_00186828(near, &push, 0, 0, 0, 0);
            }
        }
    }
}
