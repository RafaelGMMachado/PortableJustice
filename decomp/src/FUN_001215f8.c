#include "../include/function_names.h"
#include "../include/common.h"

/* EffectBunny: devolve o ator ao normal. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define POS(o) VC(V3 *, o, 0x8)
#define DESTROY(self) \
    if (self) { \
        VE *e = (VE *)((self)->vt + 0xA8); \
        ((void (*)(void *, s32))e->f)((char *)(self) + e->d, 3); \
    }

extern void *handle_target(H *);

typedef struct Emit { s32 f0; s32 f4; char *vt; s32 fC[2]; } Emit;
typedef struct Bunny {
    s32 f0;
    H h;            /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    s32 time;       /* 0x0C, quadros restantes */
    s32 total;      /* 0x10 */
    s32 done;       /* 0x14, ja' explodiu */
    s32 hidden;     /* 0x18 */
    Emit em;        /* 0x1C */
    s32 f30;        /* 0x30 */
    f32 scale;      /* 0x34 */
    f32 speed;      /* 0x38 */
    f32 factor;     /* 0x3C */
} Bunny;

typedef struct Msg { void *src; f32 amount; V3 v; s16 f14; s32 f18; } Msg;

extern s64 actor_get_flags(void *);
extern void FUN_00258300(void *);
extern void FUN_002564f0(void *, s32);
extern void FUN_002559c0(void *, s32);
extern void FUN_002561a0(void *, s32);

#define OWNER() FUN_0025a298(&self->h)
#define NAME(o) (*(s32 *)((char *)(o) + 0x2C))

static inline void v3_zero(V3 *v) { v->z = v->y = v->x = 0; }
static inline void msg_init(Msg *m, void *src, f32 amount)
{
    m->src = src;
    m->amount = amount;
    v3_zero(&m->v);
    m->f14 = 0;
    m->f18 = 0;
}
static inline void play(void *o, void *a, s32 n)
{
    VE *e = VENT(o, 0x28);
    char *t = (char *)o + e->d;

    ((void (*)(void *, void *, s32))e->f)(t, a, n);
}

void FUN_001215f8(Bunny *self)
{
    Msg msg;
    f32 a, b, k;
    s32 dead = (s32)(actor_get_flags(OWNER()) >> 23) & 1;

    VC(void, VC(void *, OWNER(), 0x138), 0x8);
    FUN_00258300(OWNER());
    VC(void, VC(void *, OWNER(), 0x140), 0x8);
    { void *o = OWNER(); FUN_002564f0(o, NAME(OWNER())); }
    { void *o = OWNER(); FUN_002559c0(o, NAME(OWNER())); }
    { void *o = OWNER(); FUN_002561a0(o, NAME(OWNER())); }
    VC1(void, VC(void *, OWNER(), 0x138), 0x48, s32, self->f30);
    if (dead) {
        {
            char *o = VC(char *, VC(void *, OWNER(), 0x120), 0x38);
            VE *e = VENT(o, 0x28);
            char *t = o + e->d;

            ((void (*)(void *, void *, s32))e->f)(t, OWNER(), 18);
        }
        msg_init(&msg, OWNER(), 1.0f);
        VC1(void, VC(void *, VC(void *, OWNER(), 0x120), 0x38), 0x10, Msg *, &msg);
        {
            char *o = VC(char *, VC(void *, OWNER(), 0x120), 0x40);
            VE *e = VENT(o, 0x10);

            ((void (*)(void *, Msg *, f32))e->f)(o + e->d, &msg, 1.0f);
        }
    }
    a = VC(f32, VC(void *, OWNER(), 0x148), 0x58);
    b = VC(f32, VC(void *, OWNER(), 0x148), 0x48);
    k = 1.0f / self->factor;
    VC1(void, VC(void *, OWNER(), 0x148), 0x50, f32, a * k);
    VC1(void, VC(void *, OWNER(), 0x148), 0x40, f32, b * k);
    VC1(void, VC(void *, VC(void *, OWNER(), 0x120), 0x48), 0x20, Emit *, &self->em);
}
