#include "../include/function_names.h"
#include "../include/common.h"
#ifdef __mips__
struct O { char p[0x50]; s64 a; s64 b; int c; int d; int e; };
#else
struct O { char p[0x50]; s64 a; s64 b; int c; int d; int e; };
#endif

void FButton_v26(struct O *o)
{
    o->b = 0;
    o->d = 1;
    o->c = 1;
    o->a = 0;
    o->e = 1;
}
