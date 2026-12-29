#include "../include/function_names.h"
struct S { char pad[0xA0]; short a; short b; };
extern void FUN_00182110(struct S *);

void FlyingText_v23(struct S *s)
{
    if (s->b < 0x1F)
        s->a -= 3;
    if (s->a < 0)
        s->a = 0;
    if (--s->b <= 0)
        FUN_00182110(s);
}
