/* Serializa o estado do objeto no buffer e devolve o numero de bytes escritos. Nomes sao
   hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* impede o cse de juntar os incrementos do cursor (o jogo soma 4 a cada gravacao) */
#define KEEP(p) asm("" : "=r"(p) : "0"(p))

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void (*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Timer {
    char pad0[0x18];
    f32 total;          /* 0x18 */
    f32 left;           /* 0x1C */
} Timer;

typedef struct Self {
    VEnt *vt;
    char pad4[0x3C];
    u64 bits;           /* 0x40 */
    char pad48[0x10];
    char f58[0x2DC];    /* 0x58 */
    char f334[0xF4];    /* 0x334 */
    Timer timer;        /* 0x428 */
} Self;

extern s64 actor_get_flags(void *);
extern Obj *StandardBehavior_v7(void *);
extern Obj *StandardBehavior_v13(void *);
extern s32 StandardSlave_v10(void *);

static inline Obj *vget(void *o, s32 slot)
{
    VEnt *e = &((Obj *)o)->vt[slot];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->d);
}

static inline s32 vint(Obj *o, s32 slot)
{
    VEnt *e = &o->vt[slot];

    return ((s32 (*)(void *))e->fn)((char *)o + e->d);
}

static inline V3 *vvec(Obj *o)
{
    VEnt *e = &o->vt[11];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->d);
}

static inline s32 mode(Self *self)
{
    if ((actor_get_flags(self) & 0x208200) == 0x208200) {
        return 1;
    }
    return (actor_get_flags(self) & 0x200000) ? 2 : 0;
}

/* a ordem dos operandos do or do jogo (bits primeiro) */
static inline s32 mode_or(s32 a, s32 b)
{
    return b | a;
}

s32 ScriptActor_v28(Self *self, s32 *buf)
{
    Timer *t = &self->timer;
    s32 *p = buf;
    s32 *start;
    s32 state;

    start = buf;
    KEEP(p);

    *p++ = vint(vget(self, 39), 8);
    KEEP(p);
    *(f32 *)p++ = t->left / t->total;
    KEEP(p);
    *p++ = (u8)(self->bits >> 50) & 0x3F;
    state = mode(self);
    if (t->left <= 0.0f) {
        state = mode_or(state, vint(StandardBehavior_v7(self->f58), 8) & 4);
    }
    if (StandardSlave_v10(self->f334)) {
        state |= 8;
    }
    *p++ = state;
    if (state & 8) {
        *(f32 *)p++ = vvec(StandardBehavior_v13(self->f58))->x;
        KEEP(p);
        *(f32 *)p++ = vvec(StandardBehavior_v13(self->f58))->y;
        KEEP(p);
        *(f32 *)p++ = vvec(StandardBehavior_v13(self->f58))->z;
        KEEP(p);
    }
    return (char *)p - (char *)start;
}
