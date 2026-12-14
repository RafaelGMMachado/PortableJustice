extern char D_006EBF58[];
extern char D_003E3EF0[];
extern char D_003FC230;
void FUN_003957d8(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003953a0(void)
{
    if (*(int *)D_006EBF58 == 0) {
        FUN_003957d8();
        FUN_00345c10(D_006EBF58, D_003E3EF0, &D_003FC230);
    }
    return D_006EBF58;
}
