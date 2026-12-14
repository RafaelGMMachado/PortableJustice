extern char D_006EB430[];
extern char D_003D9CF8[];
extern char D_003FC0C8;
void FUN_00381d38(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038e760(void)
{
    if (*(int *)D_006EB430 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EB430, D_003D9CF8, &D_003FC0C8);
    }
    return D_006EB430;
}
