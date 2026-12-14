extern char D_006EBE00[];
extern char D_003E2F48[];
extern char D_003FC160;
void FUN_00388640(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003940a0(void)
{
    if (*(int *)D_006EBE00 == 0) {
        FUN_00388640();
        FUN_00345c10(D_006EBE00, D_003E2F48, &D_003FC160);
    }
    return D_006EBE00;
}
