extern char D_006ECA40[];
extern char D_003EB068[];
extern char D_003FC280;
void FUN_0039c890(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039ea30(void)
{
    if (*(int *)D_006ECA40 == 0) {
        FUN_0039c890();
        FUN_00345c10(D_006ECA40, D_003EB068, &D_003FC280);
    }
    return D_006ECA40;
}
