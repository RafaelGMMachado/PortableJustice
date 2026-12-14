extern char D_006EB680[];
extern char D_003DC6C8[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038feb0(void)
{
    if (*(int *)D_006EB680 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB680, D_003DC6C8, &D_003FC1B0);
    }
    return D_006EB680;
}
