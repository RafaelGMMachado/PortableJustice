extern char D_006EBB90[];
extern char D_003DFBF8[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392c18(void)
{
    if (*(int *)D_006EBB90 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBB90, D_003DFBF8, &D_003FC1B0);
    }
    return D_006EBB90;
}
