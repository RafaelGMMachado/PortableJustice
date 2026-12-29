#include "../include/function_names.h"
struct Arg { int a0; int a4; int a8; int ac; };
extern char D_003FABA0;

int script_hidePlayers(void *ctx, struct Arg *arg)
{
    D_003FABA0 = arg->a4;
    return 0;
}
