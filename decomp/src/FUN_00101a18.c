#include "../include/function_names.h"
struct Arg { int a0; int a4; int a8; };
extern void FUN_0019d198(char *, void *, int);
extern void *FUN_0019d240(char *);
extern void FUN_0017a030(void *);

void script_getpv(void *ctx, struct Arg *arg)
{
    char buf[0x110];
    FUN_0019d198(buf, ctx, arg->a4);
    FUN_0017a030(FUN_0019d240(buf));
}
