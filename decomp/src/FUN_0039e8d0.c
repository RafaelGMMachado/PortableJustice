extern char D_006ECA00[];
extern char D_003EACD8[];
extern char D_003FC280;
void FUN_0039c890(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039e8d0(void)
{
    if (*(int *)D_006ECA00 == 0) {
        FUN_0039c890();
        FUN_00345c10(D_006ECA00, D_003EACD8, &D_003FC280);
    }
    return D_006ECA00;
}
