/* FUN_00120c20: construtor de BehaviorFunction (base FUN_0011b358): guarda três medidas do ator e a
 * duração mínima de 0,05. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VE {
    s16 d;
    s16 pad;
    void *f;
} VE;

typedef struct Actor {
    VE *vt;
} Actor;

/* Membro em +0x1C, com construtor próprio (FUN_0019d000). */
typedef struct Timer {
    char p0[8];
    VE *vt;             /* 0x08 */
    s32 fC;             /* 0x0C */
    s16 f10;
    s16 f12;            /* 0x12 */
} Timer;

typedef struct Self {
    char p0[8];
    VE *vt;             /* 0x08 */
    s32 fC;             /* 0x0C */
    s32 f10;            /* 0x10 */
    s32 f14;            /* 0x14 */
    s32 f18;            /* 0x18 */
    Timer timer;        /* 0x1C */
    s32 f30;            /* 0x30 */
    f32 f34;            /* 0x34 */
    f32 f38;            /* 0x38 */
    f32 f3C;            /* 0x3C */
} Self;

typedef void *(*PtrFn)(void *);
typedef s32 (*IntFn)(void *);
typedef f32 (*FloatFn)(void *);

extern VE D_003B4FF0[];
extern VE D_003B57D8[];
extern void Effect_construct(Self *, Actor *);
extern Timer *ScriptFunction_construct_0019d000(Timer *);

static inline f32 fmax_(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a > b ? a : b;
#endif
}

static inline Actor *vptr(Actor *o, s32 n)
{
    VE *e = &o->vt[n];
    return (Actor *)((PtrFn)e->f)((char *)o + e->d);
}

static inline s32 vint(Actor *o, s32 n)
{
    VE *e = &o->vt[n];
    return ((IntFn)e->f)((char *)o + e->d);
}

static inline f32 vflt(Actor *o, s32 n)
{
    VE *e = &o->vt[n];
    return ((FloatFn)e->f)((char *)o + e->d);
}

static inline void timer_init(Timer *t)
{
    ScriptFunction_construct_0019d000(t);
    t->vt = D_003B57D8;
    t->fC = 0;
    t->f12 = 0;
}

Self *EffectBunny_construct(Self *self, Actor *actor, s32 kind, f32 time)
{
    Effect_construct(self, actor);
    self->vt = D_003B4FF0;
    self->fC = kind;
    self->f10 = kind;
    self->f14 = 0;
    self->f18 = 0;
    timer_init(&self->timer);
    self->f30 = vint(vptr(actor, 39), 8);
    self->f34 = vflt(actor, 15);
    self->f38 = vflt(actor, 5);
    self->f3C = fmax_(time, 0.05f);
    return self;
}
