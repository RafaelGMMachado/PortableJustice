extern char D_006EB930[];
extern char D_003DE160[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00391878(void)
{
    if (*(int *)D_006EB930 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB930, D_003DE160, &D_003FC1B0);
    }
    return D_006EB930;
}
