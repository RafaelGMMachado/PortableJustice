extern char D_006EB950[];
extern char D_003DE338[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003919d8(void)
{
    if (*(int *)D_006EB950 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB950, D_003DE338, &D_003FC1B0);
    }
    return D_006EB950;
}
