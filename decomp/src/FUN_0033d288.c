typedef int s64 __attribute__((mode(DI))); /* long: no PC teria 32 bits */
struct O { int a; int b2; s64 b; int c; int d; s64 e; int f; int g; int h; };

struct O *FUN_0033d288(struct O *o)
{
    o->c = 0;
    o->e = 0xFF000000;
    o->d = 0;
    o->b = 0;
    o->a = 0;
    o->h = 0;
    o->f = 0;
    o->g = 0;
    return o;
}
