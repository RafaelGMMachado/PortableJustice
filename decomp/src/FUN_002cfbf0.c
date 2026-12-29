/* FUN_002cfbf0: feixe que cresce a partir de um ponto e acerta os dois jogadores.
 * Nomes sao hipoteses. */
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
struct Slot { char p0[0x6C]; struct Ent *obj; struct Ent *aux; char p74[0x44]; };
struct Self {
    V3 pos;                 /* 0x00 */
    V3 dir;                 /* 0x0C */
    V3 side;                /* 0x18 */
    f32 t;                  /* 0x24 */
    f32 grow;               /* 0x28 */
    s32 frame;              /* 0x2C */
    s32 frames;             /* 0x30 */
    s32 delay;              /* 0x34 */
    s32 f38;
    s32 hit[2];             /* 0x3C */
    s32 grabbed[2];         /* 0x44 */
    s32 beam;               /* 0x4C */
};

extern s32 lib_fixunssfsi(f32);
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
static inline s32 setstate(struct Ent *o, s32 n)
{
    struct Sub *t = o->sub[o->state];
    struct VE *e = (struct VE *)(t->vt + 0x28);

    if (!((PFII)e->f)((char *)t + e->d, n))
        return 0;
    o->next = n;
    return 1;
}
extern struct Slot D_006C2D60[];
extern void *D_003F9A88;
extern void FUN_0011dd38(void *, f32, s32, s32, s32, s32, s32);
extern s32 FUN_00145630(Ray2 *, Circle *, f32 *);
extern f32 FUN_00142db0(V3 *, V3 *, V3 *);
extern s32 FUN_001ccca8(s32);
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#endif
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, f32, f32, u32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif
extern void FUN_0018ee58(s32, V3 *, V3 *, s32, s32);
extern s32 lib_fixunssfsi(f32);
__asm__(".extern D_003F9A88, 16");

static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline struct Ent **row_(struct Ent **p, s32 i) { return (struct Ent **)((char *)p + i * sizeof(struct Slot)); }
void FUN_002cfbf0(struct Self *self)
{
    struct { V3 a; f32 p0; V3 b; f32 p1; V3 c; f32 p2; } l;
    union {
        V3 u;
        struct { V2 p0, x0, p1, x1; Ray2 ray; union { V2 v; Circle c; f32 pad[4]; } t; V2 t2, x2, n, x3, z, x4; V3 p; f32 pp; f32 hit; } r;
    } u;
    f32 k, len;
    struct Slot *tbl;
    s32 i;

    if (--self->delay < 0)
        self->frame++;
    self->grow = 1.0f - (f32)self->delay / 30.0f;
    self->t = (f32)self->frame / (f32)self->frames;
    k = self->t * 499.0f + 1.0f;
    len = self->grow * 500.0f + 0.0f;
    if (len > 500.0f)
        len = 500.0f;
    v3scale(&l.b, &self->dir, k);
    v3add(&l.a, &self->pos, &l.b);
    l.a.z += 10.0f;
    v3scale(&l.c, &self->side, len);
    v3add(&l.b, &l.a, &l.c);
    v3scale(&u.u, &self->side, len);
    v3sub(&l.c, &l.a, &u.u);
    if (!self->beam)
#ifdef __mips__
        self->beam = FUN_0018eb40(&l.b, &l.c, 100, 8, 0.0f, 0.0f, 0xFF7864C8);
#else
        self->beam = FUN_0018eb40(&l.b, &l.c, 100, 8, 0xFF7864C8, 0.0f, 0.0f);
#endif
    FUN_0018ee58(self->beam, &l.b, &l.c, 255, 750);
    v2set(&u.r.p0, l.b.x, l.b.y);
    v2set(&u.r.p1, l.c.x, l.c.y);
    v2set(&u.r.t.v, 0.0f, 0.0f);
    v2set(&u.r.t2, 0.0f, 0.0f);
    u.r.ray.o = u.r.t.v;
    u.r.ray.d = u.r.t2;
    u.r.ray.o = u.r.p0;
    v2set(&u.r.n, u.r.p1.x - u.r.p0.x, u.r.p1.y - u.r.p0.y);
    {
        f32 s = rsqrt_approx(u.r.n.x * u.r.n.x + u.r.n.y * u.r.n.y);

        v2set(&u.r.n, u.r.n.x * s, u.r.n.y * s);
    }
    u.r.t.v = u.r.n;
    u.r.ray.d = u.r.t.v;
    for (i = 0; i < 2; i++) {
        struct Ent **pp;
        f32 zero;
        Circle *cp;

        v2set(&u.r.z, 0.0f, 0.0f);
        u.r.t.c.c = u.r.z;
        *(s32 *)&u.r.t.c.r = 0;
        zero = 0.0f;
        tbl = D_006C2D60;
        {
            pp = row_(&tbl->obj, i);
        }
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
        u.r.t.c.c = u.r.z;
        u.r.t.c.r = vflt((*pp), 0x28);
        u.r.hit = zero;
        FUN_00145630(&u.r.ray, cp, &u.r.hit);
        if (!self->grabbed[i] && FUN_001ccca8(i)) {
            f32 d;

            u.r.p = *POS(*pp);
            d = FUN_00142db0(&l.a, &self->dir, &u.r.p);
            if (d >= zero && d < 84.0f) {
                struct Ent *e = *row_(&tbl->aux, i);

                if (((PFI)VENT(e, 0x78)->f)((char *)e + VENT(e, 0x78)->d)) {
                    ((PFII)VENT(e, 0x48)->f)((char *)e + VENT(e, 0x48)->d, 0);
                    self->grabbed[i] = 1;
                }
            }
        }
        if (u.r.hit > 0.0f && !self->hit[i]) {
            struct Ent **qq;
            char *base = (char *)D_006C2D60;

            base += 0x6C;
            qq = (struct Ent **)(base + i * sizeof(struct Slot));

            if (POS((*qq))->z < l.a.z + 5.0f) {
                self->hit[i] = 1;
                setstate(*qq, 2);
                FUN_0011dd38(*qq, 0.0f, 60, 0, 255, 100, 120);
#ifdef __mips__
                FUN_00163408(*qq, D_003F9A88, 100.0f, 150.0f, 0, 0, 0, 0, 0);
#else
                FUN_00163408(100.0f, 150.0f, *qq, D_003F9A88, 0, 0, 0, 0, 0);
#endif
            }
        }
    }
}
