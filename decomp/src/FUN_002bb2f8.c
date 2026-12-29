/* Construtor: classe base, dois membros de texto e os valores iniciais. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Str {
    s32 f0;
    s32 f4;
    void *vt;
    u16 len;
    u16 cap;
    u8 own;
} Str;

typedef struct Obj {
    void *vt;
    s32 f4;
    Str a;
    Str b;
    s16 f30;
    s16 pad32;
    s32 f34;
} Obj;

extern char D_003B57F0[];
extern char D_003C33B8[];
extern void IAction_construct(Obj *);
extern void ScriptFunction_construct_0019d000(Str *);

static inline void str_ctor(Str *s)
{
    ScriptFunction_construct_0019d000(s);
    s->vt = D_003B57F0;
    s->len = 0;
    s->cap = 0;
    s->own = 0;
}

Obj *StandardAction_construct(Obj *self, s32 arg)
{
    IAction_construct(self);
    self->f4 = arg;
    self->vt = D_003C33B8;
    str_ctor(&self->a);
    str_ctor(&self->b);
    self->f30 = -1;
    self->f34 = 1;
    return self;
}
