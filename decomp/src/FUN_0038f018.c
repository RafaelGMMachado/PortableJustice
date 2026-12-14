extern char D_006EB510[];
extern char D_003DB6E0[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038f018(void)
{
    if (*(int *)D_006EB510 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB510, D_003DB6E0, &D_003FC1B0);
    }
    return D_006EB510;
}
