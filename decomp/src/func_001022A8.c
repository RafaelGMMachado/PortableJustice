/* (int)((float)n * 60.0f / 60.0f); splat shows the cvt.w.s as a .word. */
#include "../include/function_names.h"
struct Arg { int a0; int a4; };

int script_getScaledTime(void *ctx, struct Arg *arg)
{
    return (int)((float)arg->a4 * 60.0f / 60.0f);
}
