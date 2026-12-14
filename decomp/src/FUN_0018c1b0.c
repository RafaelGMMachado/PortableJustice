struct Slot { char pad[0x1030]; int f1030; int f1034; };
extern void FUN_0018c0a8(void *);
extern struct Slot D_005F4558[];
extern char D_005ECC60[];

void FUN_0018c1b0(void)
{
    int i;

    FUN_0018c0a8(D_005ECC60);
    i = 0;
    do {
        if (D_005F4558[i].f1030 != 0)
            FUN_0018c0a8(&D_005F4558[i]);
        i++;
    } while (i < 0x10);
}
