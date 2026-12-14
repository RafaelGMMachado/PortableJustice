asm(".extern D_003F78C0, 4");
extern int D_003F78C0;
extern int FUN_0031c480(void);
extern int FUN_0031c488(void);
extern void FUN_001b0ac8(int a, int b, int c, int d, int e, int rgba);

int FUN_00169c70(int delta)
{
    int s0;
    int t = D_003F78C0 + delta;
    D_003F78C0 = t;
    if (t < 0)
        D_003F78C0 = 0;
    else if (t >= 0x81)
        D_003F78C0 = 0x80;
    if (D_003F78C0 != 0) {
        s0 = FUN_0031c480();
        FUN_001b0ac8(0, 0, s0, FUN_0031c488(), 7, D_003F78C0 << 24);
    }
    return D_003F78C0;
}
