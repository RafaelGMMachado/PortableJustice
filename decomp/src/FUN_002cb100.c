#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *f; } VEnt;
typedef struct { VEnt *vt; } Obj;

typedef struct { s32 w[4]; } Tmp;

typedef struct {
    s32 f00;
    s32 f04;
    const void *vt;
    s32 f0C;
    u16 f10;
    u16 f12;
    s32 pad14[3];
} Msg;

extern void *FUN_0019d8e0(void);
extern Obj *FUN_00380ef8(void *);
extern Obj *FUN_0019db60(void *, void *);
extern void ScriptFunction_construct_0019d028(Msg *, Tmp *);
extern void ScriptFunction_destroy(void *, s32);
extern char D_003B57D8[];

static inline void *vcall(void *o, s32 slot)
{
    VEnt *e = &((Obj *)o)->vt[slot];
    return ((void *(*)(void *))e->f)((char *)o + e->d);
}

static inline void msg_init(Msg *m, Tmp *t)
{
    ScriptFunction_construct_0019d028(m, t);
    m->vt = D_003B57D8;
    m->f0C = 0;
    m->f12 = 0;
}

static inline void msg_done(Msg *m)
{
    m->vt = D_003B57D8;
    ScriptFunction_destroy(m, 2);
}

void FUN_002cb100(Obj *self, s32 id)
{
    Msg m;
    Tmp t;
    Tmp *r = &t;
    void *tbl = FUN_0019d8e0();
    Obj *o = FUN_0019db60(tbl, vcall(FUN_00380ef8(vcall(vcall(self, 40), 2)), 6));

    {
        VEnt *e = &o->vt[1];
        ((void (*)(Tmp *, void *, s32))e->f)(r, (char *)o + e->d, id);
    }
    msg_init(&m, r);
    ScriptFunction_destroy(r, 2);
    {
        void *x = vcall(vcall(self, 36), 9);
        VEnt *e = &((Obj *)x)->vt[4];
        ((void (*)(void *, Msg *))e->f)((char *)x + e->d, &m);
    }
    msg_done(&m);
}
