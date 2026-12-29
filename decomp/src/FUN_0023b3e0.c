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
    u8 pad30[0x10];
    u8 f40[4];     /* 0x40 */
} Obj;

typedef struct {
    u8 pad0[8];
    VQuery *vt;    /* 0x08 */
} Alvo;

extern char D_003BB170[];
extern s32 EffectSwoosh_type(void);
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
    return e->f(p, EffectSwoosh_type());
}

static inline Comp *mgr_get39(Mgr *m)
{
    return (Comp *)m->vt[39].f((u8 *)m + m->vt[39].d);
}

static inline s32 alvo_tipo(Alvo *x)
{
    return ((s32 (*)(void *))x->vt[23].f)((u8 *)x + x->vt[23].d);
}

static inline void comp_call9(Comp *c, s32 a)
{
    c->vt[9].f((u8 *)c + c->vt[9].d, a);
}

void SpellSwordOfAtlantis_destroy(Obj *self, s32 flags)
{
    Alvo *x;

    self->vt = D_003BB170;
    comp_call9(mgr_get39(self->mgr), 0);
    x = comp_query(mgr_get(self->mgr));
    if (x && alvo_tipo(x) == 18)
        x->vt[21].f((u8 *)x + x->vt[21].d, 3);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
