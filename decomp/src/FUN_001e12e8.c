#include "../include/function_names.h"
struct O { char p[0x14C]; int f; };
extern int handle_target(int *);
int StandardPlayerBot_v8(struct O *o)
{
    int *p = &o->f;
    if (*p)
        return handle_target(p);
    return 0;
}
