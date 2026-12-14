extern char D_006EBA90[];
extern char D_003DF270[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392380(void)
{
    if (*(int *)D_006EBA90 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBA90, D_003DF270, &D_003FC1B0);
    }
    return D_006EBA90;
}
