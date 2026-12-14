extern char D_006EB570[];
extern char D_003DBB40[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038f338(void)
{
    if (*(int *)D_006EB570 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB570, D_003DBB40, &D_003FC1B0);
    }
    return D_006EB570;
}
