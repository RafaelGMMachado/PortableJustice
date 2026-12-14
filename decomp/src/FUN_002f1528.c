struct O { char pad[0x48C]; int f48c; int f490; char pad2[0x4C]; int f4e0; char pad3[0x1C]; int f500; };
extern void FUN_002f0b60(struct O *, int);
extern int FUN_00188c60(struct O *);
extern void FUN_002cb4d0(struct O *);

void FUN_002f1528(struct O *o, int a)
{
    int d;
    if (o->f500 != 0) {
        FUN_002f0b60(o, 0);
        return;
    }
    d = 240;
    o->f4e0 = FUN_00188c60(o) % d + 0x78;
    FUN_002cb4d0(o);
    o->f490 = 0;
    o->f48c = 2;
    if (a == 0) {
        o->f490 = d;
        o->f4e0 = 0x258;
    }
}
