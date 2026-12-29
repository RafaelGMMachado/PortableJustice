/* Script command: calls FUN_00196c40 with two converted floats and an int.
   EABI puts float arguments in $f12/$f13 and int arguments in $a0.. on their
   own, so the prototype order of float vs int parameters does not move any
   register.  It does change the order of the conversions: cc1 evaluates the
   arguments right to left, and the game converts +4 ($f12) before +8 ($f13),
   which happens only when the int comes last in the prototype. */
#include "../include/function_names.h"
struct Arg { int a0; int a4; int a8; int ac; };
#ifdef __mips__
extern void FUN_00196c40(float, float, int);
#else
extern void FUN_00196c40(int, float, float);
#endif

int script_createQuake(void *ctx, struct Arg *arg)
{
#ifdef __mips__
    FUN_00196c40(arg->a4, arg->a8, arg->ac);
#else
    FUN_00196c40(arg->ac, arg->a4, arg->a8);
#endif
    return 0;
}
