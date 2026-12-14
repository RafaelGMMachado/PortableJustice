struct VEnt { short delta; short index; int (*fn)(void *); };
struct G { struct VEnt *vt; };
extern struct G *D_003F81D0;
extern struct { char p[8]; volatile int c; } D_004D5B78;
extern void FUN_0031c410(int);
extern void FUN_001aa2a0(void);
extern void FUN_00172dc8(void);
extern void FUN_00146e50(int, int, int);
extern void FlushCache(int);
extern void FUN_00147d38(void);
extern int FUN_0031c578(void);
extern void FUN_0011afd0(void);

void FUN_00147c80(int a, int b)
{
    int t;
    FUN_0031c410(5);
    if (D_003F81D0 == 0)
        FUN_001aa2a0();
    D_003F81D0->vt[19].fn((char *)D_003F81D0 + D_003F81D0->vt[19].delta);
    FUN_00172dc8();
    t = D_004D5B78.c;
    FUN_00146e50(a, b, t);
    FlushCache(0);
    FUN_00147d38();
    if (FUN_0031c578() == 0)
        FUN_0011afd0();
}
