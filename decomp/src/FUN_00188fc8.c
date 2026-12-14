typedef int s64 __attribute__((mode(DI)));
struct Obj { char pad[0x50]; s64 f50; };

s64 FUN_00188fc8(struct Obj *o)
{
    return o->f50;
}
