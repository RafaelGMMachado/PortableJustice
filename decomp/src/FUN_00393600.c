extern char D_006EBCB0[];
extern char D_003E07A8[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393600(void)
{
    if (*(int *)D_006EBCB0 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBCB0, D_003E07A8, &D_003FC1B0);
    }
    return D_006EBCB0;
}
