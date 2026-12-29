#include "../include/function_names.h"
#include "../include/common.h"

/* Power::EffectGLDome::Update: leva a redoma ate' o osso do dono e a desenha. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define POS(o) VC(V3 *, o, 0x8)
#define DESTROY(self) \
    if (self) { \
        VE *e = (VE *)((self)->vt + 0xA8); \
        ((void (*)(void *, s32))e->f)((char *)(self) + e->d, 3); \
    }

extern void *handle_target(H *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }

typedef struct Sub { s32 on; s32 id; char mat[0x30]; } Sub;
extern void *lib_memset(void *, s32, s32);
extern void FUN_00383760(Sub *, V3 *, V3 *);
static inline void sub_init(Sub *s)
{
    V3 a;
    V3 b;

    s->on = 0;
    s->id = 0;
    lib_memset(s->mat, 0, 0x30);
    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 1.0f, 0.0f);
    FUN_00383760(s, &a, &b);
}
extern void handle_set(H *, void *);
static inline void h_init(H *h, void *p) { h->p = 0; handle_set(h, p); }

typedef struct Spot { s32 id; V3 pos; } Spot;
typedef struct Dome {
    s32 f0;
    H h;            /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    f32 fC;         /* 0x0C */
    Sub sub;        /* 0x10 */
    s32 nspot;      /* 0x48 */
    Spot spot[20];  /* 0x4C */
    f32 size;       /* 0x18C */
    f32 power;      /* 0x190 */
    s32 total;      /* 0x194 */
    s32 time;       /* 0x198 */
    s32 snd;        /* 0x19C */
    H shield;       /* 0x1A0 */
} Dome;
typedef struct Res { s32 name; } Res;
#define RES(o) ((*(Res **)((char *)(o) + 0x260))->name)

extern f32 FUN_001e96e8(Dome *);
extern void FUN_0017e2c0(void *, V3 *, s32, void *, s32, V3 *, s32, f32);
extern void FUN_001e9ed0(Dome *, V3 *);
extern void *FUN_0017b380(s32);
extern void *LightEffect_construct(void *, V3 *, void *, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern s32 FUN_0018ac88(void);
extern void FUN_00143180(void *, V3 *, V3 *, f32);
extern s32 FUN_0018af88(s32);
extern void FUN_0018ad50(s32);
extern void FUN_0018adc8(s32, void *);
extern void FUN_0018ad88(s32);
extern void FUN_001e9ed8(Dome *, V3 *);
extern s64 actor_get_flags(void *);

static inline s32 h_ok(H *h) { return h->p != 0; }
static inline void sub_start(Sub *s) { s->id = FUN_0018ac88(); s->on = 1; }
static inline void sub_pose(Sub *s, V3 *p, V3 *d)
{
    V3 a = *p;
    V3 b = *d;

    FUN_00143180(s->mat, &a, &b, 1.0f);
}

s32 Power_EffectGLDome_v2(Dome *self)
{
    V3 from;        /* 0x20 */
    V3 to;          /* 0x30 */
    V3 at;          /* 0x40 */
    V3 t;           /* 0x50 */
    V3 diff;        /* 0x60 */
    char *o = handle_target(&self->h);
    f32 k = FUN_001e96e8(self);
    V3 *q;
    Sub *sub;
    void *anim, *pose;
    f32 x, y, z;
    s32 ang;

    q = POS(o);
    v3_set(&to, 0.0f, 0.0f, VC(f32, handle_target(&self->h), 0x38) * 0.5f);
    x = q->x + to.x;
    y = q->y + to.y;
    z = q->z + to.z;
    from.x = x;
    from.y = y;
    from.z = z;
    anim = VC(void *, VC(void *, o, 0x138), 0x10);
    to = *POS(o);
    ang = VC(s32, o, 0x18);
    pose = VC(void *, VC(void *, VC(void *, o, 0x120), 0x40), 0x58);
    FUN_0017e2c0(anim, &to, ang, pose, 1, &from, 0, 1.0f);
    q = POS(o);
    v3_set(&at, 0.0f, 0.0f, VC(f32, o, 0x38) * 0.5f);
    v3_add(&to, q, &at);
    v3_sub(&diff, &to, &from);
    v3_scale(&t, &diff, k);
    v3_add(&at, &from, &t);
    if (h_ok(&self->shield)) {
        VC1(void, handle_target(&self->shield), 0x10, V3 *, &to);
    } else {
        DESTROY(self);
        return 0;
    }
    at = to;
    FUN_001e9ed0(self, &at);
    sub = &self->sub;
    if (!self->sub.on) {
        void *mem;

        t = from;
        t.z += 60.0f;
        mem = FUN_0017b380(0xC8);
        LightEffect_construct(mem, &t, handle_target(&self->h), 0, 0.0f, 255.0f, 0.0f, 255.0f, 0.0f, 255.0f, 0.0f, 255.0f,
                     self->size, 0.0f, 1.0f, (f32)self->total / 60.0f);
        sub->id = FUN_0018ac88();
        self->sub.on = 1;
    }
    v3_set(&t, 0.0f, 1.0f, 0.0f);
    sub_pose(&self->sub, &at, &t);
    if (!FUN_0018af88(sub->id)) {
        sub->id = FUN_0018ac88();
        self->sub.on = 1;
    }
    FUN_0018ad50(sub->id);
    FUN_0018adc8(sub->id, self->sub.mat);
    FUN_001e9ed8(self, &at);
    FUN_0018ad88(sub->id);
    if (++self->time > self->total || self->power <= 0.0f || (actor_get_flags(o) & 0x800000)) {
        DESTROY(self);
        return 0;
    }
    return 1;
}
