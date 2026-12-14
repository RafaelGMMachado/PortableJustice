extern char D_006EBF48[];
extern char D_003E3EE0[];
extern char D_003FC160;
void FUN_00388640(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00395348(void)
{
    if (*(int *)D_006EBF48 == 0) {
        FUN_00388640();
        FUN_00345c10(D_006EBF48, D_003E3EE0, &D_003FC160);
    }
    return D_006EBF48;
}
