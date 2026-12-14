extern char D_006EB720[];
extern char D_003DCDA8[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00390588(void)
{
    if (*(int *)D_006EB720 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB720, D_003DCDA8, &D_003FC1B0);
    }
    return D_006EB720;
}
