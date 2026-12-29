#include "../include/function_names.h"
struct Arg { int a0; int a4; int a8; };
extern void FUN_0019d198(char *, void *, int);
extern void *FUN_0019d240(char *);
extern void FUN_001a1318(int, void *, int);

int script_startAudio(void *ctx, struct Arg *arg)
{
    char buf[0x110];
    FUN_0019d198(buf, ctx, arg->a4);
    FUN_001a1318(1, FUN_0019d240(buf), 2);
    return 0;
}
