extern char D_006EC5D0[];
extern char D_003E6518[];
extern char D_003FC228;
void FUN_00395798(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039a1c0(void)
{
    if (*(int *)D_006EC5D0 == 0) {
        FUN_00395798();
        FUN_00345c10(D_006EC5D0, D_003E6518, &D_003FC228);
    }
    return D_006EC5D0;
}
