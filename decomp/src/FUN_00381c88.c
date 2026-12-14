extern char D_006E9D18[];
extern char D_003CB0C8[];
extern char D_003FC0D8;
void FUN_0038ab80(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00381c88(void)
{
    if (*(int *)D_006E9D18 == 0) {
        FUN_0038ab80();
        FUN_00345c10(D_006E9D18, D_003CB0C8, &D_003FC0D8);
    }
    return D_006E9D18;
}
