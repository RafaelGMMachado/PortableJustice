extern char D_006EBD90[];
extern char D_003E2EA8[];
extern char D_003FC150;
void FUN_00388410(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393e38(void)
{
    if (*(int *)D_006EBD90 == 0) {
        FUN_00388410();
        FUN_00345c10(D_006EBD90, D_003E2EA8, &D_003FC150);
    }
    return D_006EBD90;
}
