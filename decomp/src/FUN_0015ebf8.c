extern int D_003FAC4C;
extern int D_003FAC48;
extern int D_003FABF8;
extern int FUN_0014fd40(void);
extern int FUN_00110318(void);
extern int FUN_0010a648(int);

int FUN_0015ebf8(void)
{
    int r = 0;
    if (D_003FAC4C != 0 || D_003FAC48 != 0 || FUN_0014fd40() != 0 || FUN_00110318() != 0
        || FUN_0010a648(D_003FABF8) == 4 || FUN_0010a648(D_003FABF8) == 6
        || FUN_0010a648(D_003FABF8) == 5)
        r = 1;
    return r;
}
