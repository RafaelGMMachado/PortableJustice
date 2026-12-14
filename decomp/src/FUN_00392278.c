extern char D_006EBA70[];
extern char D_003DF020[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392278(void)
{
    if (*(int *)D_006EBA70 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBA70, D_003DF020, &D_003FC1B0);
    }
    return D_006EBA70;
}
