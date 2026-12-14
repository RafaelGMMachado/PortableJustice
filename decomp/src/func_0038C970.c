typedef int s64 __attribute__((mode(DI)));
struct Obj { int pad[2]; s64 v; };

int func_0038C970(struct Obj *a, struct Obj *b)
{
    return a->v == b->v;
}
