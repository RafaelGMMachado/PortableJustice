/* Float result * 1000.0f, truncated to int. */
#include "../include/function_names.h"
struct Arg { int a0; int a4; int a8; };
extern float FUN_00142d50(int);

int script_sin1000(void *ctx, struct Arg *arg)
{
    return (int)(FUN_00142d50(arg->a4) * 1000.0f);
}
