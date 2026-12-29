/* Script command: build a 0x110-byte context from the argument and forward it. */
#include "../include/function_names.h"
struct Arg { int a0; int a4; int a8; };
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d248(void *);
extern void lump_get(int);

int script_preloadResource(void *ctx, struct Arg *arg)
{
    char buf[0x110];

    FUN_0019d198(buf, ctx, arg->a4);
    lump_get(FUN_0019d248(buf));
    return 0;
}
