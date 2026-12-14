extern char D_006EBF08[];
extern char D_003E3E90[];
extern char D_003FC218;
void FUN_00395718(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003951e8(void)
{
    if (*(int *)D_006EBF08 == 0) {
        FUN_00395718();
        FUN_00345c10(D_006EBF08, D_003E3E90, &D_003FC218);
    }
    return D_006EBF08;
}
