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
    char p0[0x8C];
    char listA[0x14];
    char listB[0x74];
    s32 f118;
    char p1[4];
    s32 bounced;
    f32 lastZ;
    char p2[8];
    s32 done;
} Self;

typedef struct {
    Self *self;
    s32 mask;
    void *other;
    void *extra;
    s32 valid;
    char p[0xC];
} Msg;

typedef struct {
    void *from;
    void *to;
    f32 z;
    s32 pad;
    s32 kind;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} Hit;

typedef Obj *(*GetFn)(void *);
typedef V3 (*VecFn)(void *);
typedef void (*PushFn)(void *, void *, V3 *);
typedef V3 *(*PosFn)(void *);
typedef f32 (*HeightFn)(void *);
typedef void (*SendFn)(void *, Hit *);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

extern void handle_set(void **, void *);
extern void StandardExternalForce_v4(void *, Msg *);
extern void StandardSlave_v2(void *, Msg *);
extern void FUN_00163408(f32, f32, void *, Self *, s32, s32, s32, s32, s32);
extern void FUN_00380f70(Hit *, s32);
extern void FUN_00394208(Msg *, s32);

static inline Obj *body(Self *s) {
    VEntry *e = VENT(s, 0x118);
    return ((GetFn)e->f)((char *)s + e->d);
}

static inline V3 *get_pos(Self *s) {
    VEntry *e = VENT(s, 8);
    return ((PosFn)e->f)((char *)s + e->d);
}

static inline void handle_init(void **h, void *v) {
    *h = 0;
    handle_set(h, v);
}

static inline void msg_init(Msg *m, Self *s, s32 mask, void *x) {
    m->mask = mask;
    m->self = s;
    handle_init(&m->other, x);
    m->extra = 0;
    m->valid = 1;
}

static inline void hit_init(Hit *h, Self *s) {
    handle_init(&h->from, s);
    handle_init(&h->to, 0);
    h->z = 0.0f;
    h->kind = 0;
    h->f14 = 0;
    h->f18 = 0;
    h->f1C = 0;
    h->f20 = 0;
    h->f24 = 1;
}

static inline void set_kind(Hit *h, s32 k) { h->kind = k; }

void BreakableBarrel_v26(Self *self, s32 mask, void *x) {
    s32 touch;
    s32 low;
    s32 hard;

    if (!self->f118)
        return;
    touch = mask & 4;
    low = mask & 1;
    hard = mask & 2;
    if (touch) {
        Obj *o = body(self);
        VEntry *e = VENT(o, 0x28);
        V3 v;

        v = ((VecFn)e->f)((char *)o + e->d);
        v.z *= -0.5f;
        o = body(self);
        e = VENT(o, 0x30);
        ((PushFn)e->f)((char *)o + e->d, self, &v);
        if (self->lastZ < get_pos(self)->z) {
            if (!self->bounced) {
                self->bounced = 1;
                return;
            }
        }
    }
    if ((!self->bounced && touch) || !self->done)
        self->lastZ = get_pos(self)->z;
    if (hard || (low && !touch)) {
        Msg msg;
        Hit hit;
        Obj *o;
        VEntry *e;

        msg_init(&msg, self, mask, x);
        StandardExternalForce_v4(self->listA + 0x14, &msg);
        StandardSlave_v2(self->listA, &msg);
        hit_init(&hit, self);
        e = VENT(self, 0x148);
        o = ((GetFn)e->f)((char *)self + e->d);
        e = VENT(o, 0x48);
        hit.z = ((HeightFn)e->f)((char *)o + e->d) + 10.0f;
        set_kind(&hit, 0x10000000);
        e = VENT(self, 0xF0);
        ((SendFn)e->f)((char *)self + e->d, &hit);
        if (hard)
            FUN_00163408(200.0f, 200.0f, x, self, 0x10000000, 0, 0, 0, 0);
        FUN_00380f70(&hit, 2);
        FUN_00394208(&msg, 2);
    }
    self->done = 1;
}
