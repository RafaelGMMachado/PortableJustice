extern char D_006EC9D0[];
extern char D_003EAB70[];
extern char D_003FC280;
void FUN_0039c890(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039d340(void)
{
    if (*(int *)D_006EC9D0 == 0) {
        FUN_0039c890();
        FUN_00345c10(D_006EC9D0, D_003EAB70, &D_003FC280);
    }
    return D_006EC9D0;
}
