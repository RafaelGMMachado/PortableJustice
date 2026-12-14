extern char D_006EBF38[];
extern char D_003E3EC8[];
extern char D_003FC228;
void FUN_00395798(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003952f0(void)
{
    if (*(int *)D_006EBF38 == 0) {
        FUN_00395798();
        FUN_00345c10(D_006EBF38, D_003E3EC8, &D_003FC228);
    }
    return D_006EBF38;
}
