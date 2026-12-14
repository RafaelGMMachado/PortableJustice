struct V { int a, b, c; };
struct O { struct V a; struct V b; int p0, p1; int z0, z1, z2; };

struct O *FUN_00206378(struct O *o, struct V *p, struct V *q)
{
    o->a = *p;
    o->b = *q;
    o->z0 = 0;
    o->z1 = 0;
    o->z2 = 0;
    return o;
}
