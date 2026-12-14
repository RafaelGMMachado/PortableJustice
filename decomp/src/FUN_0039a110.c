extern char D_006EC5B0[];
extern char D_003E64E8[];
extern char D_003FC208;
void FUN_00394648(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039a110(void)
{
    if (*(int *)D_006EC5B0 == 0) {
        FUN_00394648();
        FUN_00345c10(D_006EC5B0, D_003E64E8, &D_003FC208);
    }
    return D_006EC5B0;
}
