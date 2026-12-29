#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VGet {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VGet;

typedef struct Mgr {
    VGet *vt;
} Mgr;

typedef struct VQuery {
    s16 d;
    s16 pad;
    void *(*f)(void *, s32);
} VQuery;

typedef struct Comp {
    VQuery *vt;
} Comp;

typedef struct Obj {
    u8 pad0[0x10];
    Mgr *mgr;      /* 0x10 */
    u8 pad14[0x18];
    char *vt;      /* 0x2C */
    u8 pad30[0x68];
    s32 h;         /* 0x98 */
} Obj;

extern char D_003BBA58[];
extern s32 EffectFootShuffle_type(void);
extern void FUN_00137490(void *);
extern void FUN_001a4038(s32);
extern void Spell_destroy(Obj *, s32);
extern void FUN_0017b3b0(Obj *);

static inline Comp *mgr_get(Mgr *m)
{
    return (Comp *)m->vt[42].f((u8 *)m + m->vt[42].d);
}

static inline void *comp_query(Comp *c)
{
    VQuery *e = &c->vt[4];
    u8 *p = (u8 *)c + e->d;
    return e->f(p, EffectFootShuffle_type());
}

void SpellSGColdBreath_destroy(Obj *self, s32 flags)
{
    void *x;

    self->vt = D_003BBA58;
    x = comp_query(mgr_get(self->mgr));
    if (x)
        FUN_00137490(x);
    if (self->h >= 0) {
        FUN_001a4038(self->h);
        self->h = -1;
    }
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
