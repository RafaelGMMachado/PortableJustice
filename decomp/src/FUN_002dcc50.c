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
} Obj;

typedef struct {
    VEntry *vt;
    char p0[0x484];
    s32 state;
    char p1[4];
    s32 f490;
    char p2[4];
    s32 f498;
    char p3[0xC];
    s32 f4A8;
    s32 f4AC;
    char p4[0x58];
    Obj *target;
    char p5[8];
    V3 start;
    V3 goal;
} Self;

typedef V3 *(*PosFn)(void *);
typedef void (*AngleFn)(void *, s16);

extern void FUN_002cc798(Self *);
extern void FUN_002caaf0(Self *, s32);
extern void FUN_002cb4d0(Self *);
extern void FUN_002cae10(Self *, char *);
extern s16 FUN_00142d70(f32, f32);
extern s32 lib_fixunssfsi(f32);
extern char D_003E7950[];

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

static inline V3 *get_pos(void *o) {
    VEntry *e = (VEntry *)((char *)((Obj *)o)->vt + 8);
    return ((PosFn)e->f)((char *)o + e->d);
}

static inline f32 invsqrt(f32 x) {
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_scale(V3 *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *out, V3 *a, V3 *b) {
    v3_set(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_add(V3 *out, V3 *a, V3 *b) {
    v3_set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

void FUN_002dcc50(Self *self) {
    V3 d;
    V3 dir;
    V3 goal;
    f32 dist;

    self->f490 = 0;
    self->state = 10;
    FUN_002cc798(self);
    dist = 28.800001f;
    FUN_002caaf0(self, -1);
    FUN_002cb4d0(self);
    FUN_002cae10(self, D_003E7950);
    self->f4A8 = 0;
    self->f4AC = 1;
    self->f498 = 0;
    self->start = *get_pos(self);
    {
        V3 *a = get_pos(self);
        V3 *b = get_pos(self->target);

        v3_sub(&d, a, b);
    }
    dir = d;
    dir.z = 0.0f;
    v3_scale(&dir, invsqrt(dir.x * dir.x + dir.y * dir.y + dir.z));
    {
        VEntry *e = VENT(self, 0x20);
        char *t;

        goal = dir;
        t = (char *)self + e->d;
        ((AngleFn)e->f)(t, FUN_00142d70(dir.y, dir.x));
    }
    v3_scale(&dir, dist);
    v3_add(&goal, get_pos(self->target), &dir);
    self->goal = goal;
}
