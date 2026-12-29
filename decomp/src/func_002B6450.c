#include "../include/function_names.h"
struct T { float a; float b; int c; };
struct O { char pad[0x88]; char b88; char b89; char pad2[2]; struct T t; };
extern void FUN_002b6a98(struct O *);

void StandardSteering_v1(struct O *o)
{
    struct T f;
    f.a = 10000.0f;
    f.b = -10000.0f;
    f.c = 0;
    o->b89 = 0;
    o->b88 = 0;
    o->t = f;
    FUN_002b6a98(o);
}
