extern char D_006EBA50[];
extern char D_003DEE00[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392170(void)
{
    if (*(int *)D_006EBA50 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBA50, D_003DEE00, &D_003FC1B0);
    }
    return D_006EBA50;
}
