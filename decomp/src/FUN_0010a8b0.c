/* Returns 0 for x == 1, 2, 3 or 7, else 1. */
struct Obj { char pad[0x34]; int f34; };

int FUN_0010a8b0(struct Obj *o)
{
    int x = o->f34;
    int r = 1;
    if (x == 1)
        return 0;
    if (x == 2)
        return 0;
    if (x == 3)
        return 0;
    if ((x ^ 7) == 0)
        r = 0;
    return r;
}
