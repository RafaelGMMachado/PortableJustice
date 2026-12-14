extern char D_006EB5D0[];
extern char D_003DBE10[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038f758(void)
{
    if (*(int *)D_006EB5D0 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB5D0, D_003DBE10, &D_003FC1B8);
    }
    return D_006EB5D0;
}
