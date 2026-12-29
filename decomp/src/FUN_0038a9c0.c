struct V { int a; int b; int c; } __attribute__((packed, aligned(4)));
extern void FUN_0038a7c8(struct V *, struct V *, int);

void FUN_0038a9c0(struct V *first, struct V *last)
{
    struct V *p = first;
    struct V t;

    for (; p != last; p++) {
        t = *p;
        FUN_0038a7c8(p, &t, 0);
    }
}
