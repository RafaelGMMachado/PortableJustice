/* SpellWhirlwind: gira os alvos presos em volta do dono. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Info { char pad0[0x48]; u8 kind; } Info;
typedef struct Hero {
    char pad0[0x100];
    char data[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Hero;
typedef struct Owner {
    VEnt *vt;
    char pad4[0x260 - 4];
    char **mgr;             /* 0x260 */
    char pad264[0x368 - 0x264];
    s32 player;             /* 0x368 */
    char pad36C[0x3DC - 0x36C];
    s32 alt;                /* 0x3DC */
} Owner;

/* SpellWhirlwind (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Whirl {
    s32 x0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Hero *hero;             /* 0x0C */
    Owner *owner;           /* 0x10 */
    f32 x14;
    s32 x18;
    char pad1C[0x2C - 0x1C];
    void *vt;               /* 0x2C */
    f32 x30, x34;
    f32 maxHealth;          /* 0x38 */
    f32 radius;             /* 0x3C */
    f32 x40, x44, x48, x4C, x50;
    s32 x54, x58, x5C, x60;
    f32 x64;
    s32 state;              /* 0x68 */
    s32 timer;              /* 0x6C */
    s32 limit;              /* 0x70 */
    s32 sound;              /* 0x74 */
    f32 power;              /* 0x78 */
    s32 x7C, x80, pad84;
    s64 flags[32];          /* 0x088 */
    Handle target[32];      /* 0x188 */
    s32 beam[3];            /* 0x208 */
    s32 active;             /* 0x214 */
} Whirl;

typedef struct Actor { VEnt *vt; char pad4[0x34 - 4]; s32 id; } Actor;
asm(".extern D_003FB460, 4");
asm(".extern D_003FB464, 4");
extern s32 D_003FB460;
extern s32 D_003FB464;
extern Actor *handle_target(Handle *);
extern s32 FUN_0022bf70(Whirl *, Actor *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s64 actor_get_flags(void *);
extern s32 FUN_00186828(Actor *, V3 *, void *, s32, s32, s32);

typedef Obj *(*GetFn)(void *);
typedef s32 (*IntFn)(void *);
typedef f32 (*FltFn)(void *);
typedef V3 *(*PosFn)(void *);
static inline Obj *v_obj(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((GetFn)e->fn)((char *)o + e->delta); }
static inline s32 v_int(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((IntFn)e->fn)((char *)o + e->delta); }
static inline f32 v_flt(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((FltFn)e->fn)((char *)o + e->delta); }
static inline V3 *v_pos(void *p) { Obj *o = p; VEnt *e = &o->vt[1]; return ((PosFn)e->fn)((char *)o + e->delta); }
static inline void v_set(void *p, s32 i, void *a, s32 b)
{
    Obj *o = p;
    VEnt *e = &o->vt[i];

    ((void (*)(void *, void *, s32))e->fn)((char *)o + e->delta, a, b);
}
static inline void v_set1(void *p, s32 i, s32 a)
{
    Obj *o = p;
    VEnt *e = &o->vt[i];

    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, a);
}

static inline void vset(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void vmul(V3 *r, V3 *a, f32 k) { vset(r, a->x * k, a->y * k, a->z * k); }
static inline void vadd(V3 *r, V3 *a, V3 *b) { vset(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void vsub(V3 *r, V3 *a, V3 *b) { vset(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void vscale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void vinc(V3 *v, V3 *b) { v->x += b->x; v->y += b->y; v->z += b->z; }
static inline void vdec(V3 *v, V3 *b) { v->x -= b->x; v->y -= b->y; v->z -= b->z; }
static inline f32 vdot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

extern s32 lib_fixunssfsi(f32);
/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 rsqrtf(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline u32 irand(Whirl *s)
{
    s->seed = s->seed * 0x19660D + 0x3C6EF35F;
    return s->seed >> 16;
}
static inline f32 frand(Whirl *s) { return (f32)(s32)irand(s) * 0.000015258789f; }
static inline void vrand(V3 *v, Whirl *s)
{
    v->x = 2.0f * frand(s) - 1.0f;
    v->y = 2.0f * frand(s) - 1.0f;
    v->z = 2.0f * frand(s) - 1.0f;
}
static inline void vball(V3 *out, V3 *v, Whirl *s)
{
    vset(v, 0.0f, 0.0f, 0.0f);
    do {
        vrand(v, s);
    } while (vdot(v, v) > 1.0f);
    *out = *v;
}

static inline f32 fmin_(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;

    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a < b ? a : b;
#endif
}

static inline s32 hval(Handle *h) { return h->p != 0; }
static inline s32 v_yaw(Actor *o) { VEnt *e = &o->vt[3]; return ((IntFn)e->fn)((char *)o + e->delta); }
static inline void v_setyaw(Actor *o, s16 a)
{
    VEnt *e = &o->vt[4];

    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, a);
}
static inline void v_push(Obj *o, Actor *a, V3 *v)
{
    VEnt *e = &o->vt[6];

    ((void (*)(void *, Actor *, V3 *))e->fn)((char *)o + e->delta, a, v);
}

void FUN_0022c738(Whirl *self)
{
    V3 pos, off, d, t;
    s32 i;

    if (D_003FB464 == 0) {
        D_003FB460 = irand(self) % 0xFFFE;
        D_003FB464 = 1;
    }
    D_003FB460 += (s32)(self->x40 * 6000.0f * fmin_(self->power, 1.5f));
    if (D_003FB460 > 0xFFFE)
        D_003FB460 = 0;
    pos = *v_pos(self->owner);
    for (i = 0; hval(&self->target[i]); i++) {
        Actor *o = handle_target(&self->target[i]);

        if (FUN_0022bf70(self, o)) {
            s32 id = o->id;
            f32 z = 1.25f;
            f32 c = FUN_00142c98(D_003FB460 + id);
            f32 s = FUN_00142d50(D_003FB460 + id);

            vset(&off, c * self->x30, s * self->x30, self->x30 * z);
            vadd(&d, v_pos(self->owner), &off);
            pos = d;
            vsub(&d, &pos, v_pos(o));
            vscale(&d, rsqrtf(vdot(&d, &d)));
            t = d;
            vscale(&d, self->x50);
            if (actor_get_flags(o) & ((s64)0x8000 << 18)) {
                FUN_00186828(o, &d, self->owner, 1, 0, 0);
            } else {
                vscale(&d, 0.5f);
                v_push(v_obj(o, 35), o, &d);
                FUN_00186828(o, &d, self->owner, 1, 0, 0);
            }
            v_setyaw(o, v_yaw(o) + 0x808);
        }
    }
}
