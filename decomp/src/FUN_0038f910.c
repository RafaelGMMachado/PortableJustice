extern char D_006EB600[];
extern char D_003DC130[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038f910(void)
{
    if (*(int *)D_006EB600 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB600, D_003DC130, &D_003FC1B0);
    }
    return D_006EB600;
}
