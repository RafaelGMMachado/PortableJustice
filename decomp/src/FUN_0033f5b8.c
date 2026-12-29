#include "../include/function_names.h"
#include "../include/common.h"
struct Obj {
    char pad0[0x80];
    s64 t80;
    s64 t88;
    char pad90[4];
    void *p94;
    void *p98;
    void *p9c;
};

extern void FUN_0033e868(struct Obj *, void *, int);
extern void FUN_0033e188(struct Obj *, void *, int);

void FTextField_v26(struct Obj *o)
{
    if (o->p9c)
        FUN_0033e868(o, o->p9c, 1);
    else if (o->p94)
        FUN_0033e188(o, o->p94, 1);
    o->t88 = o->t80;
}
