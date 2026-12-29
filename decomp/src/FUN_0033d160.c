#include "../include/function_names.h"
struct O { char p[0x30]; void *f30; };
extern void FUN_00331630(void *);

void FSprite_v30(struct O *o)
{
    if (o->f30)
        FUN_00331630(o->f30);
}
