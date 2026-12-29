#include "../include/function_names.h"
struct O { char p[0x148]; int f; };
extern int handle_target(int *);

int FUN_001e1390(struct O *o)
{
    int *p = &o->f;
    if (*p)
        return handle_target(p);
    return 0;
}
