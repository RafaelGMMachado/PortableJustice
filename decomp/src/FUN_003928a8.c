extern char D_006EBB30[];
extern char D_003DF8E0[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003928a8(void)
{
    if (*(int *)D_006EBB30 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBB30, D_003DF8E0, &D_003FC1B0);
    }
    return D_006EBB30;
}
