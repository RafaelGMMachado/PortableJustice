/* FUN_00215ec0 (SpellLassoYank): mira no alvo travado (menos os que nao podem ser puxados) e lanca a corda.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Part { V3 pos; V3 vel; } Part;
/* corda (curva de particulas) */
typedef struct Rope {
    s32 n;                  /* 0x00 */
    char p04[4];
    f32 len;                /* 0x08 */
    char p0C[8];
    struct Part *parts;     /* 0x14 */
    V3 end;                 /* 0x18 */
    char p24[0x38];
    f32 tail;               /* 0x5C */
    char p60[0x20];
} Rope;
typedef struct Ref { char p00[0xC]; struct Actor *obj; } Ref;
typedef struct Handle { Ref *p; } Handle;
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x10C];       /* 0x0A8 */
    Ref *lock;              /* 0x1B4 */
    char p1B8[0xA8];
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xC0];
    struct Rope *f4A0;      /* 0x4A0 */
    char p4A4[0x30];
    s32 f4D4;               /* 0x4D4 */
    char p4D8[0x220];
    char f6F8[4];           /* 0x6F8 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct SpellLassoYank {
    char p00[4];
    u32 seed;               /* 0x04 */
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
    Rope *held;             /* 0x4C */
    Rope a;                 /* 0x050 */
    Rope b;                 /* 0x0D0 */
    Rope c;                 /* 0x150 */
    Handle target;          /* 0x1D0 */
} SpellLassoYank;
typedef SpellLassoYank Self;
typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern void *EffectNoLasso_type(void);
extern void list_free_all(void *);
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
#ifdef __mips__
extern Actor *FUN_001f4d80(Actor *, f32, f32, f32, s32, s32, s64, s32);
#else
extern Actor *FUN_001f4d80(Actor *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif
/* lista de efeitos do ator: busca pelo tipo e inclui */
typedef struct Effect { char p00[8]; VE *vt; s32 fC, f10, f14, f18, f1C, f20, f24; } Effect;
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
static inline V3 *o_pos(Actor *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline void *m_10(Actor *o) { VE *e = VENT(o, 0x10); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_yaw(Actor *o) { VE *e = VENT(o, 0x18); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_height(Actor *o) { VE *e = VENT(o, 0x38); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_scale(Actor *o) { VE *e = VENT(o, 0x78); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline Actor *o_138(Actor *o) { VE *e = VENT(o, 0x138); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
static inline Actor *o_fx(Actor *o) { VE *e = VENT(o, 0x150); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline f32 rope_len(Rope *r) { return r->len; }
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}
static inline Effect *fx_find(Actor *l)
{
    VE *e = VENT(l, 0x20);
    char *t = (char *)l + e->d;

    return ((Effect *(*)(void *, void *))e->f)(t, EffectNoLasso_type());
}

extern Actor *D_003F9A94, *D_003F9AB0;

void FUN_00215ec0(Self *self)
{
    union { V2 d; Handle h; s32 pad[4]; } u;
    V3 hand;
    V3 pos;
    V3 b;
    V3 c;
    Handle *h, *g;

#ifdef __mips__
    FUN_001f4d80(self->o, 0.0f, rope_len(&self->a), 0.0f, self->o->f3DC, 1, (s64)0x8000 << 21, 1);
#else
    FUN_001f4d80(self->o, self->o->f3DC, 1, (s64)0x8000 << 21, 1, 0.0f, rope_len(&self->a), 0.0f);
#endif
    if (self->t >= self->tMax) {
        self->t = 0;
        self->tMax = 8;
        u.d.x = 1.0f;
        u.d.y = 0.0f;
        FUN_00197608(&self->c, 4, &u.d, 12.0f);
        if (self->o->lock && self->o->lock->obj) {
            Actor *t = self->o->lock->obj;

            u.h.p = 0;
            handle_set(&u.h, t);
            h = &self->target;
            handle_set(h, handle_target(&u.h));
            list_free_all(&u.h);

            {
                Actor *x = handle_target(h);

                if (x == D_003F9A94 && x && x->f4D4)
                    handle_set(h, 0);
            }
            {
                Actor *x = handle_target(h);

                if (x == D_003F9AB0 && x)
                    handle_set(h, 0);
            }
            {
                Effect *x = fx_find(o_fx(handle_target(h)));

                if (x && x->f10)
                    handle_set(h, 0);
            }
        }
        g = &self->target;
        v3_set(&hand, 0.0f, 0.0f, 0.0f);
        {
            void *m = m_10(o_138(self->o));

            pos = *o_pos(self->o);
#ifdef __mips__
            FUN_0017e2c0(m, pos, o_yaw(self->o), self->o->pool, 1, &hand, 0, 1.0f);
#else
            FUN_0017e2c0(m, BYREF_ARG(pos), o_yaw(self->o), self->o->pool, 1, &hand, 0, 1.0f);
#endif
        }
        if (!self->target.p) {
            f32 k = rope_len(&self->a);

            v3_set(&c, FUN_00142c98(o_yaw(self->o)), FUN_00142d50(o_yaw(self->o)), 0.0f);
            v3_mul(&b, &c, k);
            v3_add3(&pos, &hand, &b);
            self->tip = pos;
        } else {
            f32 k = o_height(handle_target(g));

            k = k * 0.5f * o_scale(handle_target(g));
            {
                V3 *p = o_pos(handle_target(g));

                v3_set(&b, 0.0f, 0.0f, k);
                v3_add3(&pos, p, &b);
            }
            self->tip = pos;
        }
        self->a.end = self->tip;

        FUN_00197408(&self->a, 1.0f, 0.125f);
        self->state = 1;
    }
}
