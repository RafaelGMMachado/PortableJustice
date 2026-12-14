extern char D_006EBF28[];
extern char D_003E3EB8[];
extern char D_003FC208;
void FUN_00394648(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00395298(void)
{
    if (*(int *)D_006EBF28 == 0) {
        FUN_00394648();
        FUN_00345c10(D_006EBF28, D_003E3EB8, &D_003FC208);
    }
    return D_006EBF28;
}
