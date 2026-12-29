#include "../include/function_names.h"
typedef signed short s16; typedef signed int s32;

typedef struct List {
    char pad0[8];
    char *vt;
    s32 fC;
    char pad10[2];
    s16 f12;
} List;
typedef struct Obj {
    char pad0[0x2C];
    List a;
    List b;
    s32 f54;
    s16 f58;
    s16 f5A;
    s16 f5C;
} Obj;

extern char D_003B57D8[];

void ScriptFunction_construct_0019d000(List *);
void FUN_0019d0c0(List *, List *);
void ScriptFunction_destroy(List *, s32);

static inline void list_ctor(List *l)
{
    ScriptFunction_construct_0019d000(l);
    l->vt = D_003B57D8;
    l->fC = 0;
    l->f12 = 0;
}

static inline void list_assign(List *d, List *s)
{
    FUN_0019d0c0(d, s);
    d->fC = s->fC;
    d->f12 = 0;
}

static inline void list_dtor(List *l)
{
    l->vt = D_003B57D8;
    ScriptFunction_destroy(l, 2);
}

static inline void list_reset(List *l)
{
    List tmp;

    list_ctor(&tmp);
    list_assign(l, &tmp);
    list_dtor(&tmp);
}

void StandardBehaviorThread_v1(Obj *self)
{
    list_reset(&self->a);
    list_reset(&self->b);
    self->f54 = -1;
    self->f58 = 0x22;
    self->f5A = 0;
    self->f5C = 0;
}
