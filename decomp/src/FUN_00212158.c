/* FUN_00212158 (SpellLassoCapture): procura o alvo a frente, vira o dono para ele e lanca a corda.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xC0];
    s32 f4A0;               /* 0x4A0 */
    char p4A4[0x30];
    s32 f4D4;               /* 0x4D4 */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Handle { Actor *p; } Handle;

typedef struct Rope {
    char p00[8];
    f32 len;                /* 0x08 */
    char p0C[0xC];
    V3 end;                 /* 0x18 */
    char p24[0x5C];
} Rope;

typedef struct SpellLassoCapture {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 t;                  /* 0x34 */
    s32 tMax;               /* 0x38 */
    V3 tip;                 /* 0x3C */
    char p48[4];
    s32 f4C;                /* 0x4C */
    Rope a;                 /* 0x050 */
    Rope b;                 /* 0x0D0 */
    Rope c;                 /* 0x150 */
    Handle target;          /* 0x1D0 */
} SpellLassoCapture;

#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
static inline V3 *o_pos(Actor *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_yaw(Actor *o) { VE *e = VENT(o, 0x18); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline Actor *o_138(Actor *o) { VE *e = VENT(o, 0x138); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
static inline void *m_10(Actor *o) { VE *e = VENT(o, 0x10); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

/* lista de efeitos do ator: busca pelo tipo e inclui */
typedef struct Effect { char p0[8]; VE *vt; s32 fC; } Effect;

extern void *EffectNoLasso_type(void);

static inline Actor *o_fx(Actor *o) { VE *e = VENT(o, 0x150); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }

static inline Effect *fx_find(Actor *l)
{
    VE *e = VENT(l, 0x20);
    char *t = (char *)l + e->d;

    return ((Effect *(*)(void *, void *))e->f)(t, EffectNoLasso_type());
}

typedef struct Node { struct Node *next, *prev; char p8[4]; Actor *obj; } Node;
typedef struct List { Node *head; s32 pad[3]; } List;

extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322300(V3, s32, f32, f32, s64, List *, s32, f32, s32);
#else
extern void FUN_00322300(BYREF(V3), s32, TargetMask, List *, s32, s32, f32, f32, f32);
#endif
extern s64 actor_get_flags(void *);
extern void FUN_00197608(Rope *, s32, V2 *, f32);
extern void FUN_00197408(Rope *, f32, f32);
extern void handle_set(Handle *, Actor *);
extern Actor *handle_target(Handle *);
#ifdef __mips__
extern void FUN_0017e2c0(void *, V3, s32, void *, s32, V3 *, V3 *, f32);
#else
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
#endif
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void list_free_all(List *);

static inline f32 o_height(Actor *o) { VE *e = VENT(o, 0x38); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_scale(Actor *o) { VE *e = VENT(o, 0x78); return ((f32 (*)(void *))e->f)((char *)o + e->d); }

static inline f32 rope_len(Rope *r) { return r->len; }

void FUN_00212158(SpellLassoCapture *self)
{
    List list;
    union { V3 v; V2 d; } u;
    V3 a;
    V3 b;
    V3 c;
    s64 mask;
    Node *it;
    Actor *t = 0;
    Handle *h;

    mask = ((((s64)0x8002 << 20) | 0x8080)) << 2;
    list.head = 0;
    FUN_00181bb8(&mask);
    u.v = *o_pos(self->o);
#ifdef __mips__
    FUN_00322300(u.v, o_yaw(self->o), rope_len(&self->a), 60.0f, (s64)0x8000 << 21, &list, 0, 0.0f, 1);
#else
    FUN_00322300(BYREF_ARG(u.v), o_yaw(self->o), (s64)0x8000 << 21, &list, 0, 1, rope_len(&self->a), 60.0f, 0.0f);
#endif
    FUN_00181bd0();
    for (it = list.head; it; it = it->next) {
        Actor *o = it->obj;
        Effect *x = fx_find(o_fx(self->o));

        if (x && x->fC)
            continue;
        if (actor_get_flags(o) & ((s64)0x8000 << 16)) {
            t = o;
            break;
        }
    }
    if (t) {
        Actor *o = self->o;
        VE *e = VENT(o, 0x180);
        char *th = (char *)o + e->d;

        u.v = *o_pos(t);
        ((void (*)(void *, s32, V3 *))e->f)(th, 0, &u.v);
    }
    if (self->t >= self->tMax) {
        self->t = 0;
        self->tMax = 8;
        u.d.x = 1.0f;
        u.d.y = 0.0f;
        FUN_00197608(&self->c, 4, &u.d, 12.0f);
        if (t)
            handle_set(&self->target, t);
        h = &self->target;
        v3_set(&u.v, 0.0f, 0.0f, 0.0f);
        {
            void *m = m_10(o_138(self->o));

            a = *o_pos(self->o);
#ifdef __mips__
            FUN_0017e2c0(m, a, o_yaw(self->o), self->o->pool, 1, &u.v, 0, 1.0f);
#else
            FUN_0017e2c0(m, BYREF_ARG(a), o_yaw(self->o), self->o->pool, 1, &u.v, 0, 1.0f);
#endif
        }
        if (!self->target.p) {
            f32 k = rope_len(&self->a);

            v3_set(&c, FUN_00142c98(o_yaw(self->o)), FUN_00142d50(o_yaw(self->o)), 0.0f);
            v3_mul(&b, &c, k);
            v3_add3(&a, &u.v, &b);
            self->tip = a;
        } else {
            f32 k = o_height(handle_target(h));

            k = k * 0.5f * o_scale(handle_target(h));
            {
                V3 *p = o_pos(handle_target(h));

                v3_set(&b, 0.0f, 0.0f, k);
                v3_add3(&a, p, &b);
            }
            self->tip = a;
        }
        self->a.end = self->tip;
        FUN_00197408(&self->a, 0.71f, 0.125f);
        self->state = 1;
    }
    list_free_all(&list);
}
