/* FUN_002d0468: feixe que varre a sala: gira, sobe e desce a transparência, atualiza os seis raios, solta faíscas e
 * acerta os dois jogadores. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;
typedef struct Ray2 { V2 o, d; } Ray2;
typedef struct Circle { V2 c; f32 r; } Circle;
struct VE { s16 d; s16 i; void *f; };
struct Sub { char p0[0xC]; char *vt; };
struct Ent {
    char *vt;
    char p4[0x3D8];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x34C];
    struct Sub *sub[22];    /* 0x72C */
    s32 state;              /* 0x784 */
    s32 f788;
    s32 next;               /* 0x78C */
};
struct Slot { char p0[0x6C]; struct Ent *obj; char p70[0x48]; };
struct Self {
    V3 pos;                 /* 0x00 */
    V3 a;                   /* 0x0C */
    V3 b;                   /* 0x18 */
    f32 t;                  /* 0x24 */
    s32 f28;
    s32 frame;              /* 0x2C */
    s32 frames;             /* 0x30 */
    s32 yaw;                /* 0x34 */
    s32 alpha;              /* 0x38 */
    s32 hit[4];             /* 0x3C */
    s32 beam[6];            /* 0x4C */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFR)(V3 *, void *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))

extern u32 D_003F7278;
extern s32 D_003F736C;
extern void *D_003F9A88;
extern V3 D_004D5838;
extern struct Slot D_006C2D60[];
extern char D_006CBCB0[];

extern void FUN_0011dd38(void *, f32, s32, s32, s32, s32, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 FUN_00145630(Ray2 *, Circle *, f32 *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void particle_add(char *, V3 *, V3 *, f32);
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, s32, f32, s32, f32, u32);
#define EB(x, y) FUN_0018eb40(x, y, 500, 0.0f, 8, 0.0f, 0x7864C8)
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#define EB(x, y) FUN_0018eb40(x, y, 500, 8, 0x7864C8, 0.0f, 0.0f)
#endif
extern void FUN_0018ee58(s32, V3 *, V3 *, s32, s32);
extern s32 lib_fixunssfsi(f32);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}
static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
static inline void v2set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}
static inline struct Ent **row(struct Ent **t, s32 i) { return (struct Ent **)((char *)t + i * 184); }
static inline f32 rndf(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * 0.000015258789f;
}
static inline s32 setstate(struct Ent *o, s32 n)
{
    struct Sub *t = o->sub[o->state];
    struct VE *e = (struct VE *)(t->vt + 0x28);

    if (!((PFII)e->f)((char *)t + e->d, n))
        return 0;
    o->next = n;
    return 1;
}
#define BEAM(i) if (!self->beam[i]) self->beam[i] = EB(&l.a, &l.b);

void FUN_002d0468(struct Self *self)
{
    struct { V3 d; f32 p0; V3 c; f32 p1; V3 a; f32 p2; V3 b; f32 p3; } l;
    f32 h[6];
    union {
        struct { V3 q; f32 p0; V3 t; } s;
        struct { V2 p0, x0, x1, x2, p1, x3; Ray2 ray; union { V2 v; Circle c; f32 pad[4]; } t; V2 t2, x5, n, x6, z, x7; f32 hit; } r;
    } u;
    s32 ang;
    s32 i;
    f32 w;
    s32 j;
    f32 top;

    if (++self->frame < 0)
        return;
    self->t = (f32)self->frame / (f32)self->frames;
    ang = (s32)(self->t * 65534.0f + 0.0f);
    v3set(&l.d, FUN_00142c98(ang + self->yaw), FUN_00142d50(ang + self->yaw), 0.0f);
    if (ang < 0x1555) {
        self->alpha += 10;
        if (self->alpha > 200)
            self->alpha = 200;
    }
    if (ang > 0xEAA9) {
        self->alpha -= 5;
        if (self->alpha < 0)
            self->alpha = 0;
    }
    v3scale(&l.b, &l.d, 900.0f);
    v3add(&l.c, &self->pos, &l.b);
    l.c.z += 15.0f;
    v3scale(&l.b, &l.d, 20.0f);
    v3add(&l.a, &self->pos, &l.b);
    l.a.z += 15.0f;
    l.b = l.c;
    self->a = l.a;
    self->b = l.b;
    if (self->frame == 1) {
        BEAM(0)
        BEAM(1)
        BEAM(2)
        BEAM(3)
        BEAM(4)
        BEAM(5)
    }
    w = FUN_00142c98(self->yaw + D_003F736C * 350) * 10.0f;
    h[0] = l.a.z = l.b.z = l.b.z + (w + 30.0f);
    FUN_0018ee58(self->beam[0], &l.a, &l.b, self->alpha, 500);
    w += 10.0f;
    h[1] = l.a.z = l.b.z = l.b.z + w;
    FUN_0018ee58(self->beam[1], &l.a, &l.b, self->alpha, 500);
    h[2] = l.a.z = l.b.z = l.b.z + w;
    FUN_0018ee58(self->beam[2], &l.a, &l.b, self->alpha, 500);
    h[3] = l.a.z = l.b.z = l.b.z + w;
    FUN_0018ee58(self->beam[3], &l.a, &l.b, self->alpha, 500);
    h[4] = l.a.z = l.b.z = l.b.z + w;
    FUN_0018ee58(self->beam[4], &l.a, &l.b, self->alpha, 500);
    top = l.b.z + w;
    l.b.z = top;
    l.a.z = top;
    h[5] = top;
    FUN_0018ee58(self->beam[5], &l.a, &l.b, self->alpha, 500);
    for (i = 0; i < 6; i++) {
        v3scale(&u.s.t, &l.d, 30.0f);
        v3add(&u.s.q, &l.a, &u.s.t);
        u.s.q.z = h[i] + rndf() * 15.0f;
        particle_add(D_006CBCB0, &u.s.q, &D_004D5838, 0.0f);
    }
    if (self->alpha < 16)
        return;
    v2set(&u.r.p0, l.a.x, l.a.y);
    v2set(&u.r.p1, l.b.x, l.b.y);
    v2set(&u.r.t.v, 0.0f, 0.0f);
    v2set(&u.r.t2, 0.0f, 0.0f);
    u.r.ray.o = u.r.t.v;
    u.r.ray.d = u.r.t2;
    u.r.ray.o = u.r.p0;
    v2set(&u.r.n, u.r.p1.x - u.r.p0.x, u.r.p1.y - u.r.p0.y);
    {
        f32 k = rsqrt_approx(u.r.n.x * u.r.n.x + u.r.n.y * u.r.n.y);

        v2set(&u.r.n, u.r.n.x * k, u.r.n.y * k);
    }
    u.r.t.v = u.r.n;
    u.r.ray.d = u.r.t.v;
    for (j = 0; j < 2; j++) {
        struct Ent **pp;
        f32 zero;
        Circle *cp;

                        v2set(&u.r.z, 0.0f, 0.0f);
        u.r.t.c.c = u.r.z;
        *(s32 *)&u.r.t.c.r = 0;
        zero = 0.0f;
        {
            struct Slot *t = D_006C2D60;
            pp = row(&t->obj, j);
        }

        {
            {
                f32 *x = &POS(*pp)->x;
                f32 *y = &POS(*pp)->y;
                f32 fy = *y, fx;
                do {
                    cp = &u.r.t.c;
                } while (0);
                fx = *x;
                u.r.z.y = fy;
                u.r.z.x = fx;
            }
        }
        u.r.t.c.c = u.r.z;
        u.r.t.c.r = vflt((*pp), 0x28);

        u.r.hit = zero;
        FUN_00145630(&u.r.ray, cp, &u.r.hit);
        if (u.r.hit > zero && !self->hit[j] && POS((*pp))->z + 24.0f < top) {
            struct Ent *o;

            self->hit[j] = 1;
            o = *pp;
            if (o->f3DC)
                setstate(o, 3);
            else
                setstate(o, 2);
            FUN_0011dd38(D_006C2D60[j].obj, 0.0f, 60, 0, 255, 100, 120);
            FUN_00163408(150.0f, 150.0f, D_006C2D60[j].obj, D_003F9A88, 0, 0, 0, 0, 0);
        } else if (u.r.hit == 0.0f) {
            self->hit[j] = 0;
        }
    }
}
