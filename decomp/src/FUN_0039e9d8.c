extern char D_006ECA30[];
extern char D_003EAF10[];
extern char D_003FC280;
void FUN_0039c890(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039e9d8(void)
{
    if (*(int *)D_006ECA30 == 0) {
        FUN_0039c890();
        FUN_00345c10(D_006ECA30, D_003EAF10, &D_003FC280);
    }
    return D_006ECA30;
}
