extern char D_006EB830[];
extern char D_003DD788[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00390f90(void)
{
    if (*(int *)D_006EB830 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB830, D_003DD788, &D_003FC1B0);
    }
    return D_006EB830;
}
