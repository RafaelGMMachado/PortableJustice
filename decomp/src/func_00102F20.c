#include "../include/function_names.h"
struct Arg { int a0; int a4; int a8; int ac; };
extern int D_003F7874;
extern int D_003F7878;

int script_pauseGameControl(void *ctx, struct Arg *arg)
{
    D_003F7874 = arg->a4;
    D_003F7878 = 1;
    return 0;
}
