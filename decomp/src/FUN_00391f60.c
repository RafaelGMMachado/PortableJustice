extern char D_006EBA10[];
extern char D_003DE9E0[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00391f60(void)
{
    if (*(int *)D_006EBA10 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBA10, D_003DE9E0, &D_003FC1B0);
    }
    return D_006EBA10;
}
