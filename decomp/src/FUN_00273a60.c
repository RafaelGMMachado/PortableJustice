/* Hypothesis: clear and forward. */
#include "../include/function_names.h"
struct O { int p; struct P *f4; int f8; };
extern void FUN_00106570(void *);

void CreatureAnimation_v1(struct O *o)
{
    o->f8 = 0;
    FUN_00106570((char *)o->f4 + 0xA8);
}
