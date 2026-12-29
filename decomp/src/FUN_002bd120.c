#include "../include/function_names.h"
struct E { char pad[8]; char *vt; };
extern char D_003C32B8[];
extern char D_003B57D8[];
extern void ScriptFunction_destroy(struct E *, int);
extern void StandardTarget_destroy(char *, int);
extern void FUN_0017c7e8(char *);

void StandardBehaviorThread_destroy(char *self, int flags)
{
    struct E *e;
    *(char **)self = D_003C32B8;
    e = (struct E *)(self + 0x40);
    e->vt = D_003B57D8;
    ScriptFunction_destroy(e, 2);
    e = (struct E *)(self + 0x2C);
    e->vt = D_003B57D8;
    ScriptFunction_destroy(e, 2);
    StandardTarget_destroy(self + 4, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
