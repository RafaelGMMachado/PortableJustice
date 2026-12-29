/* FUN_002b1820: um quadro de um jato (fogo/vapor) preso a um personagem: acha o alvo e o som na primeira vez, solta
 * faíscas nos cinco ossos do emissor e, a cada 15 quadros, fere os jogadores perto do segmento emissor-alvo. Nomes são
 * hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef struct Handle { void *ref; } Handle;
struct Slot { s32 busy; char p4[0x68]; void *obj; void *ride; char p74[0x44]; };
struct Self {
    char *vt;
    s16 yaw;
    char p6[0x92];
    s32 on;                 /* 0x98 */
    char *name;             /* 0x9C */
    Handle target;          /* 0xA0 */
    s32 voice;              /* 0xA4 */
    void *sound;            /* 0xA8 */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFR)(V3 *, void *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define VCALL(T, o, off, ...) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); \
    char *t_ = o_ + e_->d; ((T)e_->f)(t_, __VA_ARGS__); })
#define POS(o) ((V3 *)vget(o, 0x8))
typedef void (*PFVF)(void *, f32);
typedef void (*PFVU)(void *, u32);
typedef void (*PFVVF)(void *, V3 *, f32);

extern char D_003E5A48[], D_003E5A58[];
extern u32 D_003F7278;
extern s32 D_003F736C;
extern V3 D_004D5838;
extern struct Slot D_006C2D60[];
extern char D_006CB300[], D_006CB358[];

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_00181f50(void *, s32);
extern void *FUN_00184158(char *);
extern s64 actor_get_flags(void *);
extern void FUN_001894d0(V3 *, void *, s32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_001a36b8(s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern void handle_set(Handle *, void *);
extern void *handle_target(Handle *);
extern s32 FUN_002b21b0(void *, s32);
extern s32 lib_fixunssfsi(f32);
extern f32 sqrtf(f32);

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
static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
static inline void v3neg(V3 *r, V3 *a) { v3set(r, -a->x, -a->y, -a->z); }
static inline f32 dot3(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline void **row(void **t, s32 i) { return (void **)((char *)t + i * sizeof(struct Slot)); }
static inline void **player(struct Slot *t, s32 i) { return row(&t->obj, i); }
static inline void **ride(struct Slot *t, s32 i) { return row(&t->ride, i); }
static inline f32 rndf(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * 0.000015258789f;
}

void KryptoLaserTrap_v23(struct Self *self)
{
    struct {
        V3 a; f32 p0; V3 b; f32 p1; V3 c; f32 p2; V3 d; f32 p3; V3 e; f32 p4; V3 f; f32 p5; V3 g; f32 p6;
    } l;
    s32 k, n, i;
    Handle *h;
    s32 near = FUN_00181f50(self, 600);

    if (!self->on)
        return;
    if (!near)
        return;
    h = &self->target;
    if (!h->ref && self->name) {
        handle_set(h, FUN_00184158(self->name));
        if (!self->sound) {
            self->sound = lump_get_entry(D_003E5A48, D_003E5A58, 1);
            if (self->sound) {
                l.a = *POS(self);
                self->voice = FUN_001a4640(self->sound, &l.a, 1.0f);
                FUN_001a36b8(self->voice);
            }
        }
    }
    {
        f32 s = FUN_00142d50(self->yaw);

        v3set(&l.a, s, -FUN_00142c98(self->yaw), 0.0f);
    }
    for (k = 0; k < 5; k++) {
        FUN_001894d0(&l.b, self, k);
        particle_add(D_006CB300, &l.b, &D_004D5838, 0.0f);
        for (n = 9; n >= 0; n--) {
            V3 *p = &l.e;

            l.e.x = 2.0f * rndf() - 1.0f;
            l.e.y = 2.0f * rndf() - 1.0f;
            l.e.z = 2.0f * rndf() - 1.0f;
            v3scale(p, p, rsqrt_approx(l.e.x * l.e.x + l.e.y * l.e.y + l.e.z * l.e.z));
            l.d = *p;
            v3scale(&l.c, &l.d, 10.0f);
            if (dot3(&l.c, &l.a) > 0.0f) {
                v3neg(&l.d, &l.c);
                l.c = l.d;
            }
            particle_add(D_006CB358, &l.b, &l.c, 0.0f);
        }
        if (D_003F736C % 15 == 0 && k == 2 && self->target.ref) {
            V3 *q = &l.d;
            void *t = handle_target(h);
            f32 len;

            FUN_001894d0(q, t, FUN_002b21b0(self, 2));
            v3set(&l.c, l.d.x - l.b.x, l.d.y - l.b.y, 0.0f);
            len = sqrtf(l.c.x * l.c.x + l.c.y * l.c.y + l.c.z);
            v3scale(&l.c, &l.c, rsqrt_approx(l.c.x * l.c.x + l.c.y * l.c.y + l.c.z * l.c.z));
            l.d = l.c;
            for (i = 0; i < 2; i++) {
                void **pp = player(D_006C2D60, i);
                void **pr;
                V3 *q;
                f32 d, d2;

                if (actor_get_flags(*pp) & 0x800000)
                    continue;
                q = POS(*pp);
                v3set(&l.d, q->x - l.b.x, q->y - l.b.y, 0.0f);
                d = l.d.x * l.c.x + l.d.y * l.c.y + l.c.z * l.d.z;
                if (!(d >= -len && d <= len))
                    continue;
                l.g = l.c;
                v3scale(&l.f, &l.g, d);
                v3sub(&l.g, &l.d, &l.f);
                d2 = l.g.x * l.g.x + l.g.y * l.g.y;
                pr = ride(D_006C2D60, i);
                if (*pr && vint(*pr, 0x78) && d2 < 3600.0f) {
                    VCALL(PFVVF, *pr, 0x68, &l.g, 0.5f);
                } else if (d2 < 1600.0f) {
                    if (!D_006C2D60[i].busy) {
                        void **po = player(D_006C2D60, i);
                        f32 x, y;

                        VCALL(PFVF, vget(*po, 0x150), 0x70, 0.15f);
                        VCALL(PFVU, vget(*po, 0x138), 0x68, 0x80003200);
                        x = vflt(vget(*po, 0x148), 0x48) * 0.25f;
                        y = vflt(vget(*po, 0x148), 0x48) * 0.25f;
                        FUN_00163408(x, y, *po, self, 0x80, 0, 0, 0, 0);
                    } else {
                        FUN_00163408(20.0f, 20.0f, D_006C2D60[i].obj, self, 0x80, 0, 0, 0, 0);
                    }
                } else if (!D_006C2D60[i].busy) {
                    VCALL(PFVF, vget(D_006C2D60[i].obj, 0x150), 0x70, 1.0f);
                }
            }
        }
    }
}
