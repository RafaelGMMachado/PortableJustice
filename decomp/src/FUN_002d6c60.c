#include "../include/function_names.h"
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct VE {
    s16 d;
    s16 pad;
    void (*fn)();
} VE;

typedef struct Obj {
    char *vt;
} Obj;

typedef struct Self {
    char *vt;
    char pad4[0x500];
    s32 estado;   /* 0x504 */
    char pad508[8];
    s32 nivel;    /* 0x510 */
    char pad514[0x40];
    s32 h554;     /* 0x554 */
    s32 h558;     /* 0x558 */
} Self;

typedef struct Msg {
    s32 h0;
    s32 h4;
    f32 dano;     /* 0x8 */
    s32 hC;
    u32 flags;    /* 0x10 */
    V3 v;         /* 0x14 */
} Msg;

typedef struct Info {
    char pad0[0x2C];
    void *nome;
} Info;

extern V3 D_004D5838;
extern char D_003E7328[];
extern Info *handle_target(void *);
extern s32 lib_strcasecmp(void *, void *);
extern void ScriptActor_v30(Self *, Msg *);
extern void FUN_002d0d88(Self *, s32);
extern void FUN_002d4548(Self *);
extern void FUN_002d68a8(Self *);

#define VT(o, off) ((VE *)((o)->vt + (off)))
#define SELF(o, off) ((char *)(o) + VT(o, off)->d)

static inline Obj *barra(Self *s) {
    return ((Obj *(*)(void *))VT(s, 0x148)->fn)(SELF(s, 0x148));
}
static inline f32 atual(Obj *o) {
    return ((f32 (*)(void *))VT(o, 0x58)->fn)(SELF(o, 0x58));
}
static inline f32 maximo(Obj *o) {
    return ((f32 (*)(void *))VT(o, 0x48)->fn)(SELF(o, 0x48));
}

void boss_Brainiac_v30(Self *self, Msg *m) {
    m->flags &= 0x83FFFFFF;
    if (self->estado != 0xA && self->estado != 0xC && self->h558 == 0) {
        m->flags &= 0x83FFFFFF;
        m->v = D_004D5838;
        if (self->h554 != 0) {
            if (lib_strcasecmp(handle_target(&m->h4)->nome, D_003E7328) == 0) {
                Obj *o = ((Obj *(*)(void *))VT(self, 0x138)->fn)(SELF(self, 0x138));
                ((void (*)(void *, s32))VT(o, 0x58)->fn)(SELF(o, 0x58), 0x808080);
                ScriptActor_v30(self, m);
            } else {
                m->dano *= 0.5f;
                ScriptActor_v30(self, m);
            }
        } else {
            s32 muda = 0;
            f32 novo = 0.0f;
            f32 resta;
            f32 frac;

            resta = atual(barra(self)) - m->dano;
            frac = resta / maximo(barra(self));
            if (self->nivel == 1 && frac < 0.75f) {
                f32 lim;
                muda = 1;
                lim = maximo(barra(self)) * 0.75f;
                novo = atual(barra(self)) - lim;
                FUN_002d0d88(self, 0);
            }
            if (self->nivel == 2 && frac < 0.5f) {
                f32 lim;
                muda = 1;
                lim = maximo(barra(self)) * 0.5f;
                novo = atual(barra(self)) - lim;
                FUN_002d0d88(self, 0);
            }
            if (self->nivel == 3 && frac < 0.25f) {
                f32 lim;
                muda = 1;
                lim = maximo(barra(self)) * 0.25f;
                novo = atual(barra(self)) - lim;
                FUN_002d0d88(self, 0);
            }
            if (muda) {
                m->dano = novo;
            }
            ScriptActor_v30(self, m);
        }
        if (atual(barra(self)) <= 0.0f) {
            if (self->h554 == 0) {
                FUN_002d4548(self);
            } else {
                FUN_002d68a8(self);
            }
        }
    }
}
