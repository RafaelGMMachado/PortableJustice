/* FUN_001cba28: solta o objeto seguro pelo personagem na direcao do alvo (nomes sao hipoteses).
 * Tipos e inlines seguem a irma FUN_001ca728. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VE { s16 d; s16 i; void *f; };
typedef struct Ref { char p[0xC]; void *obj; } Ref;
typedef struct Handle { Ref *p; s32 pad[3]; } Handle;
typedef struct Node { struct Node *next; char p[8]; void *obj; } Node;
typedef struct List { Node *head; s32 pad[2]; } List;

struct Obj {
    char *vt;       /* 0x000 */
    s16 ang;        /* 0x004 */
    char p6[0x362];
    s32 f368;       /* 0x368 */
    char p36C[0x10];
    s32 f37C;       /* 0x37C */
    char p380[0x5C];
    s32 f3DC;       /* 0x3DC */
    char p3E0[0x44C];
    s32 f82C;       /* 0x82C */
};

struct Row { s32 kind; char p[0xB4]; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })
#define VCALL2(T, o, off, x, y) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x, y); })

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef s16 (*PFS)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFVI)(void *, s32);
typedef void (*PFVPV)(void *, void *, V3 *);
typedef void (*PFVPI)(void *, void *, s32);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define WEAPON(o) VCALL(PFP, o, 0x128)
#define FLAGS(o) VCALL(PFP, o, 0x138)
#define ANG(o) VCALL(PFS, o, 0x18)

extern void handle_set(Ref **, void *);
extern void *handle_target(void *);
extern void list_free_all(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s16 FUN_00142d70(f32, f32);
extern s32 lib_fixunssfsi(f32);
#ifdef __mips__
extern f32 FUN_001bc138(s32, V3 *, V3 *, f32, s32);
#else
extern f32 FUN_001bc138(s32, V3 *, V3 *, s32, f32);
#endif
extern f32 FUN_00166388(void);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern s64 actor_get_flags(void *);
extern void FUN_001ca648(struct Obj *);
extern void FUN_001cc6b8(struct Obj *);
extern s32 FUN_00167d10(void);
#ifdef __mips__
extern void FUN_00322300(V3 *, s32, f32, f32, s64, List *, s32, f32, s32);
#else
extern void FUN_00322300(V3 *, s32, TargetMask, List *, s32, s32, f32, f32, f32);
#endif
extern float sqrtf(float);

extern s32 D_003F7368;
extern void *D_003F9A88;
extern struct Row D_006C2D60[];

static inline void hcopy(Handle *h, void *src) { h->p = 0; handle_set(&h->p, handle_target(src)); }

static inline s32 href_is(Ref **h, void *x)
{
    s32 r = 0;

    if (*h)
        r = (*h)->obj == x;
    return r;
}

static inline s32 ang_over(s32 d, s32 lim)
{
    return (s32)((f32)__builtin_abs(d) * 0.0054932479f) > lim;
}

static inline void list_free(List *l) { list_free_all(l); }

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_normalize(V3 *v)
{
    f32 s = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
}

union FloatBits { f32 f; u32 u; };

static inline f32 invsqrt(f32 x)
{
    union FloatBits in, out;

    in.f = x;
    out.u = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3norm(V3 *r, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
    *r = *v;
}

#define FLAGS_AND(o, mask)                                        \
    do {                                                          \
        char *f_ = FLAGS(o);                                      \
        struct VE *e_ = VENT(f_, 0x48);                           \
        char *t_ = f_ + e_->d;                                    \
        s32 v_ = VCALL(PFI, FLAGS(o), 0x40);                      \
                                                                  \
        ((PFVI)e_->f)(t_, v_ & (mask));                           \
    } while (0)

void FUN_001cba28(struct Obj *o, f32 unused, f32 speed)
{
    Handle h;
    V3 dir;
    union {
        struct { V3 vel; f32 p0; V3 t; } fwd;
        struct { List list; char pad[0x14]; V3 pos; f32 p0; V3 tmp; f32 p1; V3 d; } seek;
        struct { V3 a; f32 p0; V3 b; f32 p1; V3 d; f32 p2[9]; V3 t; } hit;
    } u;
    s16 ang;
    s32 kind;

    hcopy(&h, VCALL(PFP, WEAPON(o), 0x18));
    ang = ANG(o);
    o->f37C = 0;
    v3set(&dir, 0.0f, 0.0f, 0.0f);

    if (actor_get_flags(handle_target(&h)) & ((s64)0x8000 << 19)) {
        v3set(&u.fwd.vel, FUN_00142c98(ang), FUN_00142d50(ang), 0.0f);
        dir = u.fwd.vel;
        v3_normalize(&dir);
        {
            char *p = VCALL(PFP, handle_target(&h), 0x118);
            struct VE *e = VENT(p, 0x30);
            char *self = p + e->d;
            void *a = handle_target(&h);
            
            u.fwd.t = dir;
            v3set(&u.fwd.vel, u.fwd.t.x * 20.0f, u.fwd.t.y * 20.0f, u.fwd.t.z * 20.0f);
            ((PFVPV)e->f)(self, a, &u.fwd.vel);
        }
    } else {
        void *target;
        Node *n;

        target = 0;
        u.seek.list.head = 0;
        u.seek.pos = *POS(o);
        ang = ANG(o);
#ifdef __mips__
        FUN_00322300(&u.seek.pos, ang, 250.0f, 60.0f, (s64)0xC000 << 21, &u.seek.list, 0, 0.0f, 1);
#else
        FUN_00322300(&u.seek.pos, ang, (s64)0xC000 << 21, &u.seek.list, 0, 1, 250.0f, 60.0f, 0.0f);
#endif

        n = u.seek.list.head;
        while (n) {
            void *x = n->obj;

            if (!x)
                {
                n = n->next;
                continue;
            }
            if (href_is(VCALL(PFP, WEAPON(o), 0x18), x))
                {
                n = n->next;
                continue;
            }
            if (!(actor_get_flags(x) & ((s64)0x8000 << 21)))
                {
                n = n->next;
                continue;
            }
            if (actor_get_flags(x) & ((s64)0x8000 << 22))
                goto next;
            if (D_003F9A88) {
                f32 dy = POS(D_003F9A88)->y - POS(o)->y;
                V3 *p1 = POS(D_003F9A88);
                V3 *p2 = POS(o);
                s16 a = FUN_00142d70(dy, p1->x - p2->x);
                s16 d = a - ANG(o);

                target = D_003F9A88;
                if (ang_over(d, 0x18))
                    target = 0;
            } else {
                target = x;
            }
            break;
        next:
            n = n->next;
        }

        if (target) {
            f32 len;

            u.seek.pos = *POS(target);
            u.seek.tmp = *POS(o);
            u.seek.pos.z += VCALL(PFF, target, 0x38) * 0.5f;
            u.seek.tmp.z += VCALL(PFF, o, 0x38) * 1.1f;
            v3set(&u.seek.d, u.seek.pos.x - u.seek.tmp.x, u.seek.pos.y - u.seek.tmp.y, u.seek.pos.z - u.seek.tmp.z);
            dir = u.seek.d;
            len = sqrtf(dir.x * dir.x + dir.y * dir.y);
            if (len < 75.0f) {
                if (!o->f3DC) {
                    dir.z = -5.0f;
                } else {
                    v3set(&u.seek.d, FUN_00142c98(ANG(o)), FUN_00142d50(ANG(o)), 0.1f);
                    dir = u.seek.d;
                }
            } else if (!o->f3DC) {
                dir.z += len * 0.4f;
            }
        } else {
            v3set(&u.seek.pos, FUN_00142c98(ANG(o)), FUN_00142d50(ANG(o)), 0.3f);
            dir = u.seek.pos;
        }

        v3_normalize(&dir);
        {
            f32 k = 450.0f;

            if (speed != 0.0f)
                k = speed;
            v3_scale(&dir, k);
        }
        {
            char *p = VCALL(PFP, handle_target(&h), 0x118);
            struct VE *e = VENT(p, 0x30);
            char *self = p + e->d;

            ((PFVPV)e->f)(self, handle_target(&h), &dir);
        }
        {
            char *p = VCALL(PFP, VCALL(PFP, handle_target(&h), 0x120), 0x38);
            struct VE *e = VENT(p, 0x28);
            char *self = p + e->d;

            ((PFVPI)e->f)(self, handle_target(&h), 0xF);
        }
        list_free(&u.seek.list);
    }

    VCALL1(PFV, WEAPON(o), 0x28, o);
    {
        u.hit.a = *POS(handle_target(&h));
        u.hit.b = *POS(o);
        u.hit.b.z = u.hit.a.z;
        v3set(&u.hit.d, u.hit.a.x - u.hit.b.x, u.hit.a.y - u.hit.b.y, u.hit.a.z - u.hit.b.z);
        if (u.hit.d.x * u.hit.d.x + u.hit.d.y * u.hit.d.y == 0.0f) {
            v3set(&u.hit.t, FUN_00142c98(o->ang), FUN_00142d50(o->ang), 0.0f);
            u.hit.d = u.hit.t;
        }
        v3norm(&u.hit.t, &u.hit.d);
        {
            f32 r = VCALL(PFF, handle_target(&h), 0x28);
            v3set(&u.hit.a, u.hit.a.x + u.hit.d.x * r, u.hit.a.y + u.hit.d.y * r, u.hit.a.z + u.hit.d.z * r);
        }
        v3set(&u.hit.t, u.hit.a.x - u.hit.b.x, u.hit.a.y - u.hit.b.y, u.hit.a.z - u.hit.b.z);
#ifdef __mips__
        if (FUN_001bc138(D_003F7368, &u.hit.b, &u.hit.t, 1.0f, 7) != -1.0f) {
#else
        if (FUN_001bc138(D_003F7368, &u.hit.b, &u.hit.t, 7, 1.0f) != -1.0f) {
#endif
            f32 f = VCALL(PFF, VCALL(PFP, handle_target(&h), 0x148), 0x48);
            void *tgt;

            f = f / FUN_00166388() + 10.0f;
            tgt = handle_target(&h);
            FUN_00163408(f, f, tgt, tgt, 0, 0, 0, 0, 0);
        }
    }
    o->f82C = 0;
    FUN_001ca648(o);
    FUN_001cc6b8(o);
    actor_get_flags(handle_target(&h));

    kind = D_006C2D60[o->f368].kind;
    if (kind == 9)
        FLAGS_AND(o, ~2);
    else if (kind == 11 || kind == 12)
        FLAGS_AND(o, ~1);
    else if (kind == 3 && FUN_00167d10() == 0xB)
        FLAGS_AND(o, ~1);
    list_free_all(&h);
}
