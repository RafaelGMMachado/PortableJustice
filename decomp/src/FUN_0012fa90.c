/* FUN_0012fa90: o personagem defende um golpe: bloqueia o que vem pela frente e, se for um projétil, devolve-o para
 * um alvo próximo, para a frente ou refletido. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef struct Handle { void *ref; } Handle;
struct Node { s32 p0[3]; struct Ent *obj; };
struct List { struct Node *head; s32 pad[3]; };
struct Res { void *f0; };
struct Ent {
    char *vt;
    char p4[0x58];
    Handle owner;           /* 0x05C */
    char p60[0x48];
    char pool[0x1B8];       /* 0x0A8 */
    struct Res *res;        /* 0x260 */
    char p264[0x520];
    s32 state;              /* 0x784 */
    s32 f788;
    s32 next;               /* 0x78C */
};
struct Hit { s32 f0; Handle from; f32 damage; s32 fC; s32 kind; };
struct Self {
    s32 f0;
    Handle h;               /* 0x04 */
    s32 f8;
    u32 on : 1;             /* 0x0C */
    u32 dir : 2;
    u32 dir2 : 2;
    u32 rest : 27;
    s32 f10;
    s32 f14;
    void *anim[4];          /* 0x18 */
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
#define YAW(o) vint(o, 0x18)
#define TEAM ((s64)0xF000 << 21)

extern u32 D_003F7278;
extern char D_003CAF90[];

extern f32 sqrtf(f32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void list_free_all(void *);
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern f32 FUN_00187d78(void *, V3 *);
extern f32 FUN_00187e50(void *, V3 *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void handle_set(void *, void *);
extern void *handle_target(void *);
#ifdef __mips__
extern void FUN_00322300(V3 *, s32, f32, f32, s64, struct List *, s32, f32, s32);
#else
extern void FUN_00322300(V3 *, s32, TargetMask, struct List *, s32, s32, f32, f32, f32);
#endif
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
static inline f32 dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline s32 is(s32 a, s32 b) { return a == b; }
static inline s32 open(struct Self *self, struct Ent *me)
{
    s32 r = 0;

    if (!self->on || !is(me->state, 15) || (!is(me->next, -1) && !is(me->next, 15)))
        r = 1;
    return r;
}
static inline void play(struct Self *self, struct Ent *me)
{
    FUN_00106a88(0.05f, me->pool, self->anim[self->dir], 0x806);
}

void EffectWWomanBlock_v3(struct Self *self, struct Hit *in)
{
    struct List list;
    V3 p, v, s, n, d;
    V3 r60, r70, r80;
    s64 mask;
    struct Ent *me = handle_target(&self->h);
    struct Ent *from;

    if (open(self, me))
        return;
    from = handle_target(&in->from);
    if (in->kind & 0x20)
        return;
    if (!from)
        return;
    {
        void *o = handle_target(&self->h);

        if (!(FUN_00187d78(o, POS(from)) > -0.1f))
            return;
    }
    if (in->kind & 0x8000)
        in->damage *= 0.5f;
    else
        in->damage = 0.0f;
    if (!(actor_get_flags(from) & 0x40000000)) {
        u16 k;

        do {
            k = rnd() % 3;
        } while (k == self->dir);
        self->dir = k;
        play(self, me);
    } else {
        struct Ent *target;
        s32 dir;
        f32 a;

        mask = (((s64)0x8102 << 20) | 0x8080) << 2;
        list.head = 0;
        target = 0;
        FUN_00181bb8(&mask);
        p = *POS(me);
#ifdef __mips__
        FUN_00322300(&p, YAW(me), 204.0f, 120.0f, (s64)0x8000 << 21, &list, 0, 0.0f, 1);
#else
        FUN_00322300(&p, YAW(me), (s64)0x8000 << 21, &list, 0, 1, 204.0f, 120.0f, 0.0f);
#endif
        FUN_00181bd0();
        if (list.head)
            target = list.head->obj;
        dir = 0;
        a = FUN_00187e50(me, POS(from));
        if (a < -0.2f)
            dir = 1;
        else if (a > 0.2f)
            dir = 2;
        self->dir = dir;
        play(self, me);
        {
            V3 *q = &v;
            void *c = vget(from, 0x118);
            struct VE *e = VENT(c, 0x28);

            ((PFR)e->f)(q, (char *)c + e->d);
        }
        v3set(&p, -v.x, -v.y, -v.z);
        {
            s32 k = 3;
            if (dir) {
                asm(""); /* impede o movn */
                k = dir;
            }
            self->dir2 = k;
        }
        if (target) {
            f32 len = sqrtf(dot(&p, &p));

            v = *POS(target);
            v.z += vflt(target, 0x38) * 0.65f;
            v3sub(&d, &v, POS(from));
            v3scale(&d, &d, rsqrt_approx(dot(&d, &d)));
            n = d;
            v3scale(&s, &n, len);
            p = s;
        } else if (dir == 0) {
            f32 c = FUN_00142c98(YAW(me));

            v3set(&v, c, FUN_00142d50(YAW(me)), 0.0f);
            v3scale(&s, &v, sqrtf(dot(&p, &p)));
            p = s;
        } else {
            V3 *a = POS(from);
            V3 *b = POS(handle_target(&self->h));
            f32 k;

            v3set(&v, a->x - b->x, a->y - b->y, 0.0f);
            v3scale(&v, &v, rsqrt_approx(v.x * v.x + v.y * v.y + v.z));
            s = v;
            k = dot(&p, &v);
            r80 = v;
            v3scale(&r70, &r80, k);
            v3sub(&r60, &p, &r70);
            v3set(&n, r60.x + r60.x, r60.y + r60.y, r60.z + r60.z);
            v3sub(&s, &p, &n);
            p = s;
        }
        {
            void *snd = lump_get_entry(me->res->f0, D_003CAF90, 1);

            if (snd)
                FUN_001a43f8(snd, me, 1.0f);
        }
        {
            s64 f = actor_get_flags(from);

            FUN_00188fd0(from, f | (actor_get_flags(me) & TEAM));
        }
        handle_set(&from->owner, me);
        VCALL(void (*)(void *, void *, V3 *), vget(from, 0x118), 0x30, from, &p);
        list_free_all(&list);
    }
    self->f10 = 0x13;
}
