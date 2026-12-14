typedef unsigned int u16;

struct Q { char p[0x60]; u16 f5C; };

extern void *FUN_0025a298(void *);
extern struct Q **D_006CA758[];

u16 FUN_002a0ee8(int i)
{
    void **h = (void **)&D_006CA758[i];
    char *q;

    if (!*h)
        q = 0;
    else
        q = FUN_0025a298(h);
    return (*(u16 *)(q + 0x60)) & 0x7;
}
