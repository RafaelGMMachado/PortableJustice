extern char D_006ECA20[];
extern char D_003EAED8[];
extern char D_003FC280;
void FUN_0039c890(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039e980(void)
{
    if (*(int *)D_006ECA20 == 0) {
        FUN_0039c890();
        FUN_00345c10(D_006ECA20, D_003EAED8, &D_003FC280);
    }
    return D_006ECA20;
}
