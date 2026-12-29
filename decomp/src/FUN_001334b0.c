#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Node { s32 a, b; struct VEnt *vt; s32 flags; } Node;
typedef struct Mgr { struct VEnt *vt; } Mgr;
struct R { s32 state; char q[0xB4]; };
typedef struct Obj { struct VEnt *vt; char p[0x364]; s32 player; char p36C[0x784 - 0x36C]; s32 f784, f788, f78C; } Obj;
extern struct R D_006C2D60[];
extern void *EffectGlanternFly_type(void);
extern void *FUN_0017b380(s32);
extern Node *EffectGlanternFly_construct(void *, void *);
typedef Mgr *(*GetMgr)(void *);
typedef Node *(*Find)(void *, void *);
typedef s32 (*Add)(void *, void *);
typedef void (*Dtor)(void *, s32);

static inline s32 busy(Obj *self)
{
    s32 st = D_006C2D60[self->player].state;
    s32 r = 0;
    if (st == 5 || st == 7 || st == 8)
        r = 1;
    return r;
}
static inline Mgr *mgr(Obj *self)
{
    struct VEnt *e = self->vt;
    return ((GetMgr)e[42].fn)((char *)self + e[42].delta);
}

static inline s32 add(Mgr *m, Node *n)
{
    return ((Add)m->vt[2].fn)((char *)m + m->vt[2].delta, n);
}

s32 FUN_001334b0(Obj *self)
{
    if (busy(self) && (self->f78C == 8 || self->f784 == 8 || self->f784 == 6)) {
        Mgr *m = mgr(self);
        struct VEnt *e = &m->vt[4];
        Node *n;
        Node *o;
        m = (Mgr *)((char *)m + e->delta);
        n = ((Find)e->fn)(m, EffectGlanternFly_type());
        if (n) {
            n->flags |= 1;
            return 0;
        }
        o = EffectGlanternFly_construct(FUN_0017b380(16), self);
        if (add(mgr(self), o))
            return 1;
        if (o)
            ((Dtor)o->vt[21].fn)((char *)o + o->vt[21].delta, 3);
    }
    return 0;
}
