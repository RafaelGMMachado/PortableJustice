/* FUN_0027cb60: um projétil acerta alguma coisa: monta a mensagem do impacto, pede o dano à arma e, se a arma
 * manda, crava o modelo do projétil no osso atingido. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat33 { f32 m[9]; } Mat33;
struct VE { s16 d; s16 i; void *f; };
struct Ref { s32 p0[3]; void *obj; };
typedef struct Handle { struct Ref *ref; } Handle;
typedef struct Msg { void *from; s32 kind; Handle to; s32 fC; s32 f10; } Msg;
struct Weapon { char p0[8]; s32 flags; s32 fC; char *vt; };
struct Mover { s32 p; V3 v; };
struct Self {
    char *vt;
    char p4[0x54];
    struct Weapon *weapon;  /* 0x58 */
    Handle owner;           /* 0x5C */
    struct Mover mover;     /* 0x60 */
    char p70[0x38];
    char sub[0xC];          /* 0xA8 */
    s16 life;               /* 0xB4 */
};
struct Stick {
    void *model;            /* 0x00 */
    void *anim;             /* 0x04 */
    Mat33 m;                /* 0x08 */
    s32 bone;               /* 0x2C */
    f32 size;               /* 0x30 */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFVV)(void *, V3 *, V3 *);
typedef void (*PFR)(V3 *, void *);
typedef void (*PFH)(void *, struct Self *, void *, f32 *, s32 *);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s64 vget64(void *o, s32 off) { struct VE *e = VENT(o, off); return ((s64 (*)(void *))e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define YAW(o) vint(o, 0x18)
#define SKEL(o) vget(vget(o, 0x138), 0x10)
#define ANIM(o) vget(vget(o, 0x138), 0x20)
#define TEAM ((s64)0xF000 << 21)

extern void FUN_00136da8(void *, struct Stick *);
extern void FUN_00140f80(Mat33 *);
extern void FUN_00141040(Mat33 *, Mat33 *, Mat33 *);
extern void FUN_001417d8(Mat33 *, s32, s16);
extern void FUN_00142930(Mat33 *, Mat33 *);
extern s16 FUN_00142d70(f32, f32);
extern void list_free_all(void *);
extern void FUN_0017d850(void *, s64, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
extern void FUN_00180f88(void *, void *, V3 *, s32, s32, V3 *, s32, Mat33 *, f32);
extern void FUN_00182110(void *);
extern s64 actor_get_flags(void *);
extern void handle_set(void *, void *);
extern void *handle_target(void *);
extern s32 FUN_0027b9a0(void *, V3 *);
extern V3 *StandardExternalForce_v5(V3 *, struct Mover *);
extern void StandardEffects_v11(void *, Msg *);
extern s32 lib_fixunssfsi(f32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00394208(Msg *, s32);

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
static inline s32 is(Handle *h, void *o)
{
    s32 r = 0;

    if (h->ref)
        r = h->ref->obj == o;
    return r;
}
static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }
static inline void msg_init(Msg *m, void *from, s32 kind, void *to)
{
    m->from = from;
    m->kind = kind;
    m->to.ref = 0;
    handle_set(&m->to, to);
    m->fC = 0;
    m->f10 = 1;
}
static inline void mzero(Mat33 *m) { lib_memset(m, 0, sizeof(Mat33)); }
static inline void stick_init(struct Stick *s)
{
    s->model = 0;
    s->anim = 0;
    mzero(&s->m);
    s->bone = -1;
    s->size = 0.0f;
    FUN_00140f80(&s->m);
}
#define HIT(self, q) { \
    struct Weapon *w_ = self->weapon; \
    struct VE *e_ = (struct VE *)(w_->vt + 0x28); \
    char *t_ = (char *)w_ + e_->d; \
    V3 *p_ = POS(self); \
    q = &u.v; \
    FUN_002b7a50(q, &self->mover); \
    ((PFVV)e_->f)(t_, p_, q); \
}

#define HIT2(self, q) { \
    struct Weapon *w_ = self->weapon; \
    struct VE *e_ = (struct VE *)(w_->vt + 0x28); \
    char *t_ = (char *)w_ + e_->d; \
    V3 *p_ = POS(self); \
    q = &u.v; \
    FUN_002b7a50(q, mv); \
    ((PFVV)e_->f)(t_, p_, q); \
}

static inline void hfree(Handle *h) { list_free_all(h); }

void ActorProjectile_v26(struct Self *self, s32 kind, void *who)
{
    Msg msg;
    union { V3 v; Handle h; } u;

    if (who && is(&self->owner, who))
        return;
    msg_init(&msg, self, kind, who);
    StandardEffects_v11(self->sub, &msg);
    if ((kind & 1) && !(self->weapon->flags & 0x20)) {
        self->life = -1;
        {
            V3 *q;
            HIT(self, q)
        }
        FUN_00182110(self);
        FUN_00394208(&msg, 2);
        return;
    }
    if (who && !(self->weapon->flags & 0x40)) {
        f32 damage = 0.0f;
        s32 done = 0;

        if (!(actor_get_flags(who) & ((s64)0x8000 << 19)) || !(self->weapon->flags & 0x10)) {
            s64 mine = actor_get_flags(self) & TEAM;
            s64 his = actor_get_flags(who) & TEAM;

            if (his != (actor_get_flags(handle_target(&self->owner)) & TEAM)) {
                struct Weapon *w = self->weapon;
                struct VE *e = (struct VE *)(w->vt + 0x30);

                ((PFH)e->f)((char *)w + e->d, self, who, &damage, &done);
            }
            if ((actor_get_flags(who) & TEAM) == mine && !(self->weapon->flags & 0x80))
                done = 1;
            if (damage > 0.0f || done) {
                s32 stick;
                struct Mover *mv;
                s64 tmp;
                V3 *q;
                Handle *h;
                s32 bone;

                mv = &self->mover;
                tmp = 0;
                stick = 0;
                HIT2(self, q)
                if ((actor_get_flags(who) & TEAM) != ((s64)0x8000 << 18)) {
                    s64 t = actor_get_flags(who) & TEAM;

                    tmp = 1;
                    h = (Handle *)q;
                    h->ref = 0;
                    handle_set(h, handle_target(&self->owner));
                    stick = t != (actor_get_flags(handle_target(h)) & TEAM) && (self->weapon->flags & 1)
                        && SKEL(self) && ANIM(self);
                }
                if (tmp)
                    hfree(&u.h);
                if (stick) {
                    V3 pos;
                    V3 v;
                    V3 n;
                    s32 x0, y0, z0, x1, y1, z1, dx, dy, dz, size;

                    pos = *POS(self);
                    FUN_0017d850(SKEL(self), vget64(vget(self, 0x138), 0x30), &x0, &y0, &z0, &x1, &y1, &z1);
                    dx = x1 - x0;
                    dy = y1 - y0;
                    dz = z1 - z0;
                    size = *imax(&dx, imax(&dy, &dz));
                    if (self->weapon->flags & 8) {
                        V3 *r = &v;
                        void *c = vget(self, 0x118);
                        struct VE *e = VENT(c, 0x28);

                        ((PFR)e->f)(r, (char *)c + e->d);
                        v3scale(&v, &v, rsqrt_approx(v.x * v.x + v.y * v.y + v.z * v.z));
                        n = v;
                        v3scale(&v, &v, (f32)size);
                        v3add(&pos, &pos, &v);
                    }
                    bone = FUN_0027b9a0(who, &pos);
                    if (bone) {
                        void *sk = SKEL(who);
                        Mat33 a, b;
                        V3 p;
                        struct Stick st;
                        V3 w;

                        v3set(&v, 0.0f, 0.0f, 0.0f);
                        mzero(&a);
                        mzero(&b);
                        {
                            void *an = vget(vget(vget(who, 0x120), 0x40), 0x58);

                            p = *POS(who);
                            FUN_00180f88(sk, an, &p, YAW(who), bone, &v, 0, &a, vflt(who, 0x78));
                        }
                        stick_init(&st);
                        FUN_00142930(&a, &a);
                        FUN_00140f80(&b);
                        StandardExternalForce_v5(&p, mv);
                        p.z = 0.0f;
                        v3scale(&p, &p, rsqrt_approx(p.x * p.x + p.y * p.y + p.z));
                        w = p;
                        FUN_001417d8(&b, 2, FUN_00142d70(p.y, p.x) + 0x4000);
                        FUN_00141040(&st.m, &b, &a);
                        st.model = SKEL(self);
                        st.anim = ANIM(self);
                        st.bone = bone;
                        st.size = (f32)size;
                        FUN_00136da8(who, &st);
                    }
                }
                if (!(self->weapon->flags & 2))
                    FUN_00182110(self);
            }
        }
    }
    FUN_00394208(&msg, 2);
}
