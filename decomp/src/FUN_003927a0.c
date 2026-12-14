extern char D_006EBB10[];
extern char D_003DF7D0[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003927a0(void)
{
    if (*(int *)D_006EBB10 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBB10, D_003DF7D0, &D_003FC1B0);
    }
    return D_006EBB10;
}
