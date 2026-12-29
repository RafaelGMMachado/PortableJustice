#include "../include/function_names.h"
struct E { char pad[8]; char *vt; };
extern char D_003C33B8[];
extern char D_003B57F0[];
extern void ScriptFunction_destroy(struct E *, int);
extern void FUN_0017c7e8(char *);

void StandardAction_destroy(char *self, int flags)
{
    struct E *e;
    *(char **)self = D_003C33B8;
    e = (struct E *)(self + 0x1C);
    e->vt = D_003B57F0;
    ScriptFunction_destroy(e, 2);
    {
        struct E *e2 = (struct E *)(self + 8);
        e2->vt = D_003B57F0;
        ScriptFunction_destroy(e2, 2);
    }
    if (flags & 1)
        FUN_0017c7e8(self);
}
