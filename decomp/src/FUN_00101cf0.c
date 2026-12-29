#include "../include/function_names.h"
struct Arg { int a0; int a4; int a8; };
extern void FUN_001a4038(int);

int script_stopSequence(void *ctx, struct Arg *arg)
{
    FUN_001a4038(arg->a4);
    return 0;
}
