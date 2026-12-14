extern char D_006EBF78[];
extern char D_003E3F18[];
extern char D_003FC150;
void FUN_00388410(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00395450(void)
{
    if (*(int *)D_006EBF78 == 0) {
        FUN_00388410();
        FUN_00345c10(D_006EBF78, D_003E3F18, &D_003FC150);
    }
    return D_006EBF78;
}
