#include "../include/function_names.h"
struct P { char p0[0x34]; int f34; int f38; int f3c; };
struct Q { char p0[0x830]; struct P *p; };
struct S { char p0[0xc]; int flags; };
extern struct Q *handle_target(void *a);

void FUN_00135208(struct S *s)
{
    struct P *p = handle_target((char *)s + 4)->p;
    if (s->flags & 0x10) {
        p->f38 = 0;
        p->f34 = 1;
        p->f3c = 1;
    } else {
        p->f38 = 0;
        if (s->flags & 0xc)
            p->f34 = 1;
        else
            p->f34 = 0;
        if ((s->flags & 0xc) == 8)
            p->f3c = 1;
        else
            p->f3c = 0;
    }
}
