#include "../include/function_names.h"
typedef int s64 __attribute__((mode(DI))); /* long: no PC teria 32 bits */
struct O { int a; short b; char p0[2]; s64 c; int d; int e; char p1[0x10]; int f; char * g; };
extern char D_003C7BA0[];

struct O *FCharacter_construct(struct O *o, int a, short b)
{
    o->a = a;
    o->g = D_003C7BA0;
    o->b = b;
    o->c = 0;
    o->e = 0;
    o->d = 0;
    o->f = 0;
    return o;
}
