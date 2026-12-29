#include "../include/function_names.h"
struct Arg { int a0; int a4; int a8; };
extern void FUN_00169c70(int);

void script_hudFadeScreen(void *ctx, struct Arg *arg)
{
    FUN_00169c70(arg->a4);
}
