extern char D_006EBB40[];
extern char D_003DF8F8[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392900(void)
{
    if (*(int *)D_006EBB40 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBB40, D_003DF8F8, &D_003FC1B8);
    }
    return D_006EBB40;
}
