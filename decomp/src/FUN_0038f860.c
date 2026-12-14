extern char D_006EB5F0[];
extern char D_003DBF88[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038f860(void)
{
    if (*(int *)D_006EB5F0 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB5F0, D_003DBF88, &D_003FC1B8);
    }
    return D_006EB5F0;
}
