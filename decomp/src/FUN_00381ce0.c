extern char D_006E9D28[];
extern char D_003CB0E0[];
extern char D_003FC0D8;
void FUN_0038ab80(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00381ce0(void)
{
    if (*(int *)D_006E9D28 == 0) {
        FUN_0038ab80();
        FUN_00345c10(D_006E9D28, D_003CB0E0, &D_003FC0D8);
    }
    return D_006E9D28;
}
