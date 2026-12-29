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
} Obj;

typedef struct {
    char p0[0xC];
    s32 id;
} Ref;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} State;

typedef struct {
    char p0[0x13C];
    Obj *actor;
    char p1[8];
    Ref *owner;
    Ref *target;
    char p2[0x14];
    s32 stamp;
    char p3[0x10];
    char *data;
    s32 flags;
} Self;

typedef V3 *(*PosFn)(void *);

extern Obj *handle_target(Ref **);
extern f32 FUN_00142c98(s16);
extern f32 FUN_00142d50(s16);
extern s32 FUN_001cca60(Obj *);
extern s32 lib_fixunssfsi(f32);
extern s32 D_003F736C;

static inline V3 *get_pos(Obj *o) {
    VEntry *e = (VEntry *)((char *)o->vt + 8);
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

static inline f32 v3_dot(V3 *a, V3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void v3_norm(V3 *v, f32 n) {
    v3_scale(v, invsqrt(n + v->z));
}

static inline f32 facing(V3 *d, Obj *o) {
    V3 fw;

    fw = *d;
    v3_set(&fw, FUN_00142c98(o->angle), FUN_00142d50(o->angle), 0.0f);
    return v3_dot(&fw, d);
}

static inline V3 *v3_normp(V3 *v, f32 n) {
    v3_scale(v, invsqrt(n + v->z));
    return v;
}

s32 FUN_001e1ff0(Self *self) {
    V3 d;
    V3 fw;
    f32 dist2;
    s32 flags;

    Ref **h = &self->target;

    if (*h) {
        V3 *a = get_pos(handle_target(h));
        V3 *b = get_pos(self->actor);

        v3_set(&d, a->x - b->x, a->y - b->y, 0.0f);
        dist2 = d.x * d.x + d.y * d.y;
        {
            V3 *p = v3_normp(&d, dist2);
            Obj *o = self->actor;

            fw = *p;
            v3_set(&fw, FUN_00142c98(o->angle), FUN_00142d50(o->angle), 0.0f);
            if (v3_dot(&fw, &d) < 0.8f)
                return 0;
        }
        if (self->flags & 1) {
            if ((self->flags & 0x1E) == 4) {
                State *s = (State *)(self->data + 0x360);

                if (s->f4 || s->f10 || s->fC)
                    return 1;
            }
            if ((self->flags & 0x1E) == 10)
                return 1;
            if ((self->flags & 0x1E) == 12 && FUN_001cca60(self->actor))
                return 1;
        }
        {
            f32 r = 84.0f;
            Ref *a = self->owner;
            s32 same = 0;

            if (a && self->target)
                same = a->id == self->target->id;
            if (same && D_003F736C - self->stamp < 5)
                return 1;
            if (!(dist2 < r * r))
                return 0;
        }
    }
    return 1;
}
