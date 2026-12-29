#include "../include/function_names.h"
typedef signed int s32;

typedef struct { s32 w[3]; } List;
typedef struct Self {
    s32 f0;
    s32 f4;
    List f8;
    List f14;
    s32 f20;
    List f24;
    List f30;
    s32 f3C;
} Self;

void ScriptFunction_construct_0019d000(List *);
void FUN_0019d0c0(List *, List *);
void ScriptFunction_destroy(List *, s32);

static inline void list_clear(List *l)
{
    List tmp;

    ScriptFunction_construct_0019d000(&tmp);
    FUN_0019d0c0(l, &tmp);
    ScriptFunction_destroy(&tmp, 2);
}

void StandardScripting_v1(Self *self)
{
    self->f4 = 0;
    list_clear(&self->f8);
    list_clear(&self->f14);
    self->f20 = 0;
    list_clear(&self->f24);
    list_clear(&self->f30);
    self->f3C = 0;
}
