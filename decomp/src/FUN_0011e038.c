#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct H { void *p; } H;
struct VE { s16 d; s16 i; void *f; };
struct Trail { s32 fx; V3 a; V3 b; s32 time; H h; };
struct Mgr { char p0[0x5C]; s32 count; char p60[0x194]; struct Trail *slot[60]; };

typedef struct Obj {
    s32 f0;             /* 0x00 */
    H h;                /* 0x04, handle do dono */
    char *vt;           /* 0x08 */
    char padC[0x20];
    s32 f2C;            /* 0x2C, quadros restantes */
    f32 f30;            /* 0x30, dano por segundo */
    s32 f34;            /* 0x34, quadro inicial */
    s32 f38;            /* 0x38, cor */
    s32 f3C;            /* 0x3C */
    s32 f40;            /* 0x40 */
    H h44;              /* 0x44, handle do atacante */
} Obj;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = (struct VE *)(*(char **)o_ + (off)); ((T)e_->f)(o_ + e_->d); })

extern u32 D_003F7278;
extern s32 D_003F736C;
extern char D_004D4398[];
extern char D_004D43F0[];
extern V3 D_004D5838;

/* operator new do jogo; o gcc 2.95 so' marca o retorno como "sem alias" pelo nome da funcao */
#ifdef __mips__
extern void *__builtin_new(s32) __asm__("FUN_0017c778");
#else
extern void *FUN_0017c778(s32);
#define __builtin_new FUN_0017c778
#endif
extern void *handle_target(H *);
extern void handle_set(H *, void *);
extern s64 actor_get_flags(void *);
extern s32 FUN_00180d48(void *);
extern s32 FUN_00180e10(void *, s32);
#ifdef __mips__
extern void FUN_00180e30(void *, s32);
#else
extern void FUN_00180e30(void *, long long);
#endif
extern void FUN_00180f88(void *, void *, V3 *, s32, s32, V3 *, f32 *, s32, f32);
extern struct Mgr *FUN_00296300(void);
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);

static inline void *hget(H *h)
{
    return handle_target(h);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void v3_addto(V3 *v, V3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static inline void v3_mul(V3 *v, f32 k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void trail_init(struct Trail *t)
{
    v3_zero(&t->a);
    v3_zero(&t->b);
    t->h.p = 0;
    handle_set(&t->h, 0);
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 rndf(void)
{
    return (f32) (s32) rnd() * 0.000015258789f;
}

#define POS(o) VCALL(PFP, o, 8)

static inline u32 rgba(s32 r, s32 g, s32 b, s32 a)
{
    return r | (g << 8) | (b << 16) | (a << 24);
}

#define BONE(self, frame, pos, outY) \
    FUN_00180f88(VCALL(PFP, VCALL(PFP, hget(&(self)->h), 0x138), 0x10), \
                 VCALL(PFP, VCALL(PFP, VCALL(PFP, hget(&(self)->h), 0x120), 0x40), 0x58), \
                 &D_004D5838, VCALL(PFI, hget(&(self)->h), 0x18), frame, pos, outY, 0, \
                 VCALL(PFF, hget(&(self)->h), 0x78))

static inline void trail_add(struct Mgr *mgr, V3 *pa, V3 *pb, void *owner, s32 r, s32 g, s32 b_, s32 time)
{
    s32 k;

    for (k = 0; k < 0x3C; k++) {
        if (!mgr->slot[k]) {
            struct Trail *t = __builtin_new(0x24);
            V3 a, b;

            trail_init(t);
            t->a = *pa;
            t->b = *pb;
            t->time = time;
            handle_set(&t->h, owner);
            {
                void *rf = t->h.p;

                a = *pa;
                b = *pb;
                if (rf) {
                    v3_addto(&a, POS(hget(&t->h)));
                    v3_addto(&b, POS(hget(&t->h)));
                }
            }
#ifdef __mips__
            t->fx = FUN_0018eb40(&a, &b, 10.0f, 0xC8, 8, rgba(r, g, b_, 0xC8), 0.5f);
#else
            t->fx = FUN_0018eb40(&a, &b, 0xC8, 8, rgba(r, g, b_, 0xC8), 10.0f, 0.5f);
#endif
            mgr->slot[k] = t;
            mgr->count++;
            break;
        }
    }
}

static inline V3 rnd_ball(void)
{
    V3 r;

    v3_set(&r, 0.0f, 0.0f, 0.0f);
    do {
        v3_set(&r, 2.0f * rndf() - 1.0f, 2.0f * rndf() - 1.0f, 2.0f * rndf() - 1.0f);
    } while (r.x * r.x + r.y * r.y + r.z * r.z > 1.0f);
    return r;
}

s32 EffectShock_v2(Obj *self)
{
    s32 count = FUN_00180d48(VCALL(PFP, VCALL(PFP, hget(&self->h), 0x138), 0x10));

    if (count == 0)
        return 1;
    {
        s32 ok1 = 0;
        s32 ok2;
        s32 i = 0;
        s32 j;
        s32 fa, fb;
        void *anim = VCALL(PFP, VCALL(PFP, hget(&self->h), 0x138), 0x10);

        FUN_00180e30(anim, VCALL(PFI, VCALL(PFP, hget(&self->h), 0x138), 0x30));
        fa = (s32) rnd() % count;
        fb = (s32) rnd() % count;
        for (; i < 5; i++, fa = (s32) rnd() % count) {
            if (FUN_00180e10(anim, fa)) {
                ok1 = 1;
                break;
            }
        }
        ok2 = 0;
        for (j = 0; j < 5; j++, fb = (s32) rnd() % count) {
            if (FUN_00180e10(anim, fb)) {
                ok2 = 1;
                break;
            }
        }
        if (ok1 && ok2) {
            V3 pa, pb;
            f32 outY;

            v3_set(&pa, 0.0f, 0.0f, 0.0f);
            v3_set(&pb, 0.0f, 0.0f, 0.0f);
            BONE(self, fa, &pa, &outY);
            BONE(self, fb, &pb, &outY);
            trail_add(FUN_00296300(), &pa, &pb, hget(&self->h), self->f38, self->f3C, self->f40, 1);
            {
                V3 vel = rnd_ball();
                V3 pos;
                V3 *q;

                v3_mul(&vel, 21.6f);
                vel.z += 1.633f;
                q = POS(hget(&self->h));
                v3_set(&pos, q->x + pb.x, q->y + pb.y, q->z + pb.z);
                particle_add(D_004D4398, &pos, &vel, 0.0f);
                if (rnd() % 10 == 0) {
                    v3_mul(&vel, 0.25f);
                    particle_add(D_004D43F0, &pos, &vel, 0.0f);
                }
            }
            if (!(actor_get_flags(hget(&self->h)) & 0x800000)) {
                s32 step = 15;

                if (D_003F736C % step == 0) {
                    u32 flags = 0x40;

                    if ((D_003F736C - self->f34) % 120 == 0)
                        flags = 0x4000040;
                    if (self->f30 > 0.0f) {
                        void *me = hget(&self->h);
                        void *src = hget(&self->h44);
                        f32 dmg = self->f30 * (f32) step;

                        FUN_00163408(dmg, dmg, me, src, flags, 0, 0, 0, 0);
                    }
                }
            } else {
                self->f2C = 0;
            }
        }
        if (--self->f2C <= 0) {
            if (self != 0) {
                struct VE *e = (struct VE *) (self->vt + 0xA8);
                ((void (*)(void *, s32)) e->f)((char *) self + e->d, 3);
            }
        }
    }
    return 1;
}
