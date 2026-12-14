extern char D_006EBF88[];
extern char D_003E3F28[];
extern char D_003FC170;
void FUN_003886c0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003954a8(void)
{
    if (*(int *)D_006EBF88 == 0) {
        FUN_003886c0();
        FUN_00345c10(D_006EBF88, D_003E3F28, &D_003FC170);
    }
    return D_006EBF88;
}
