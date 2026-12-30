/* FUN_00214658 (SpellLassoSpin): giro: roda o dono, arrasta o alvo na ponta da corda e derruba quem estiver no caminho.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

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
typedef struct SpellLassoSpin {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x14];
    s32 f28;                /* 0x28 */
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 t;                  /* 0x34 */
    s32 tMax;               /* 0x38 */
    V3 tip;                 /* 0x3C */
    char p48[4];
    f32 dist;               /* 0x4C */
    s32 speed;              /* 0x50 */
    s32 phase;              /* 0x54 */
    s32 yaw;                /* 0x58 */
    s32 sound;              /* 0x5C */
    Rope *held;             /* 0x60 */
    Rope a;                 /* 0x064 */
    Rope b;                 /* 0x0E4 */
    Rope c;                 /* 0x164 */
    Handle target;          /* 0x1E4 */
} SpellLassoSpin;
typedef SpellLassoSpin Self;
typedef struct CheatLevel { s32 n; } CheatLevel;
typedef struct ListNode { struct ListNode *next, *prev; char p08[4]; Actor *obj; } ListNode;
typedef struct List { ListNode *head; } List;
typedef struct Iter { s32 f0; ListNode *cur; s32 pad[6]; } Iter;
typedef struct Pad { char p00[0x18]; f32 x, y; } Pad;
extern f32 sqrtf(f32); /* FUN_0036e610 */
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern void list_free_all(void *);
extern s64 actor_get_flags(void *);
extern Actor *handle_target(Handle *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern short FUN_00142d70(f32, f32);
extern Pad *player_pad_input(s32);
extern s32 FUN_00181660(s32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322300(V3, s32, f32, f32, s64, List *, s32, f32, s32);
#else
extern void FUN_00322300(BYREF(V3), s32, TargetMask, List *, s32, s32, f32, f32, f32);
#endif
#ifdef __mips__
extern void FUN_00174ce0(Iter *, List *, s32);
#else
extern void FUN_00174ce0(Iter *, List *, long long);
#endif
extern void FUN_00174dc8(Iter *);
extern void FUN_00174d78(Iter *, s32);
extern s32 FUN_001d2628(void *);
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
static inline V3 *o_pos(Actor *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_yaw(Actor *o) { VE *e = VENT(o, 0x18); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline Actor *o_118(Actor *o) { VE *e = VENT(o, 0x118); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
/* metodo 2 da propria magia: encerra */
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline s32 *imin(s32 *a, s32 *b) { return *b < *a ? b : a; }
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}
static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

extern char D_003F8970[];
extern s64 D_003F7D88;

/* chamadas virtuais com argumentos: o this e a entrada saem antes dos argumentos */
#define PUSH(m, who, v) ({ Actor *m_ = (m); VE *e_ = VENT(m_, 0x30); char *t_ = (char *)m_ + e_->d; \
    ((void (*)(void *, Actor *, V3 *))e_->f)(t_, who, v); })
#define SETF(m, x) ({ Actor *m_ = (m); VE *e_ = VENT(m_, 0x60); char *t_ = (char *)m_ + e_->d; \
    ((void (*)(void *, s32))e_->f)(t_, x); })

static inline void list_free(List *l) { list_free_all(l); }

void FUN_00214658(Self *self)
{
    V3 v;
    V3 d;
    V3 at;
    V3 push;
    union { V3 v; List l; s32 pad[4]; } u;
    V3 t50;
    V3 w;
    Iter it;
    V3 t90;
    s32 lim;
    s64 mask;
    Handle *h = &self->target;
    Actor *tgt;

    if (!self->target.p || (actor_get_flags(handle_target(h)) & 0x800000)) {
        spell_end(self);
        return;
    }
    {
        Pad *p = player_pad_input(self->o->f368);

        if (sqrtf(p->x * p->x + p->y * p->y) >= 0.1f) {
            f32 k = level(self) * 3.0f + 12.0f;
            s32 a = FUN_00142d70(p->x, p->y);
            s32 cam = FUN_00181660(self->o->f368);
            s16 ang = (s16)(a - 0x41C2) - cam;
            Actor *m = o_118(self->o);
            VE *e = VENT(m, 0x30);
            char *t = (char *)m + e->d;
            Actor *o = self->o;

            v3_set(&v, k * FUN_00142c98(ang), k * FUN_00142d50(ang), 0.0f);
            ((void (*)(void *, Actor *, V3 *))e->f)(t, o, &v);
        }
    }
    if (self->dist > 192.0f)
        self->dist *= 0.9f;
    else if (self->dist < 96.0f)
        self->dist *= 1.1f;
    tgt = handle_target(h);
    v = *o_pos(tgt);
    v3_sub3(&d, &v, o_pos(self->o));
    self->phase += (s32)((FUN_00142d50(self->phase + 0xBFFE) * 0.5f + 1.0f) * self->speed);
    self->phase %= 0xFFFE;
    {
        Actor *o = self->o;
        VE *e = VENT(o, 0x20);

        ((void (*)(void *, s16))e->f)((char *)o + e->d, self->yaw + self->phase);
    }
    self->speed += 2;
    lim = (s32)(stat(self, D_003F8970) * 3.0f * 800.0f * 0.5f);
    self->speed = *imin(&self->speed, &lim);
    {
        f32 r = self->dist;

        v3_set(&push, FUN_00142c98(o_yaw(self->o)), FUN_00142d50(o_yaw(self->o)), 0.0f);
        v3_mul(&at, &push, r);
        v3_sub3(&u.v, &at, &d);
        v3_mul(&push, &u.v, 60.0f);
    }
    {
        Actor *m = o_118(tgt);
        VE *e = VENT(m, 0x30);
        char *t = (char *)m + e->d;

        t50 = push;
        v3_mul(&u.v, &t50, 0.9f);
        ((void (*)(void *, Actor *, V3 *))e->f)(t, tgt, &u.v);
    }
    mask = D_003F7D88 | ((s64)0x8000 << 22);
    u.l.head = 0;
    FUN_00181bb8(&mask);
    w = *o_pos(self->o);
#ifdef __mips__
    FUN_00322300(w, o_yaw(self->o), self->dist, 30.0f, 0, &u.l, 0, 12.0f, 1);
#else
    FUN_00322300(BYREF_ARG(w), o_yaw(self->o), 0, &u.l, 0, 1, self->dist, 30.0f, 12.0f);
#endif
    FUN_00181bd0();
    {
        ListNode *n;

        FUN_00174ce0(&it, &u.l, 0);
        n = it.cur;
        while (n) {
            Actor *o = n->obj;

            if (o && !(actor_get_flags(o) & 0x100000) && o != handle_target(h)) {
                if ((actor_get_flags(o) & 0x40000000) && (actor_get_flags(o) & ((s64)0x8000 << 21))) {
                    Actor *m = o_118(o);
                    VE *e = VENT(m, 0x30);
                    char *t = (char *)m + e->d;

                    t90 = push;
                    v3_mul(&w, &t90, 1.0f);
                    ((void (*)(void *, Actor *, V3 *))e->f)(t, o, &w);
                } else if (actor_get_flags(o) & ((s64)0x8000 << 21)) {
                    Actor *m = o_118(o);
                    VE *e = VENT(m, 0x30);
                    char *t = (char *)m + e->d;

                    w = push;
                    v3_mul(&t90, &w, 0.5f);
                    ((void (*)(void *, Actor *, V3 *))e->f)(t, o, &t90);
                }
            }
            FUN_00174dc8(&it);
            n = it.cur;
        }
        FUN_00174d78(&it, 2);
    }
    if (FUN_001d2628(self->o->f6F8) && self->t > 60)
        spell_end(self);
    list_free(&u.l);
}
