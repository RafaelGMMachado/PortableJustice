extern int FUN_0031c398(void);
extern int FUN_0031c358(void);
extern int FUN_0017b4e0(void);
extern int D_003FAC48;
extern int D_003FAC4C;

int FUN_001651b0(int arg0)
{
    int s1;
    int s0;
    int t;
    int r;

    s1 = FUN_0031c398();
    s0 = FUN_0031c358();
    s0 = s0 - FUN_0017b4e0();
    s1 = s1 - s0;
    t = (s1 > -1) ? s1 : s1 + 0x3FF;
    r = t >> 10;
    if (arg0 == 0) {
        if (D_003FAC48 == 0) {
            if (D_003FAC4C == 0)
                r = r - 0x1F1;
        }
    }
    return r;
}
