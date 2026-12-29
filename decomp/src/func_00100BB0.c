/* %gp_rel only in the delay slot: plain extern, no early .extern (gp-delay-slot). */
#include "../include/function_names.h"
struct Arg { int a0; int a4; int a8; };
extern int D_003F75A0;

int script_setWaveDetail(void *ctx, struct Arg *arg)
{
    if (arg->a4)
        D_003F75A0 = 1;
    else
        D_003F75A0 = 0;
    return 0;
}
