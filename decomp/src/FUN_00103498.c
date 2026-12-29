#include "../include/function_names.h"
struct Arg { int a0; int a4; int a8; int ac; };
extern void FUN_0015ead0(int, float);

int script_shakeCamera(void *ctx, struct Arg *arg)
{
    FUN_0015ead0(0, (float)arg->a4);
    return 0;
}
