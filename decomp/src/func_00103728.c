#include "../include/function_names.h"
struct Arg { int a0; int a4; int a8; int ac; };
extern int D_003F6EE0;

int script_setSaveInhibit(void *ctx, struct Arg *arg)
{
    D_003F6EE0 = arg->a4;
    return 0;
}
