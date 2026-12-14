typedef int s64 __attribute__((mode(DI)));
struct O { char p[8]; s64 v; };

void func_0038C988(struct O *a, struct O *b)
{
    a->v = b->v;
}
