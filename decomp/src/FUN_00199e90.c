struct V3 { int x, y, z; };
struct E { struct V3 a; struct V3 b; };
extern struct E *FUN_0017c7a0(int);

struct E *FUN_00199e90(int unused, int n)
{
    struct E *arr = FUN_0017c7a0(n * 0x18);

    int i = n - 1;
    if (n != 0) {
        struct V3 *q = &arr->b;
        do {
            q[-1].x = 0;
            q[-1].y = 0;
            q[-1].z = 0;
            q->x = 0;
            q->y = 0;
            q->z = 0;
            q = (struct V3 *)((char *)q + 0x18);
        } while (--i != -1);
    }
    return arr;
}
