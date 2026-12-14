extern char D_006EBD30[];
extern char D_003E1350[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393a20(void)
{
    if (*(int *)D_006EBD30 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBD30, D_003E1350, &D_003FC1B0);
    }
    return D_006EBD30;
}
