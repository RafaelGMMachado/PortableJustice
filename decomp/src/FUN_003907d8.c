extern char D_006EB760[];
extern char D_003DCFF0[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003907d8(void)
{
    if (*(int *)D_006EB760 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB760, D_003DCFF0, &D_003FC1B0);
    }
    return D_006EB760;
}
