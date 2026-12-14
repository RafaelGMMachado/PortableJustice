extern char D_006EC9E0[];
extern char D_003EAB88[];
extern char D_003FC0C8;
void FUN_00381d38(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039d398(void)
{
    if (*(int *)D_006EC9E0 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EC9E0, D_003EAB88, &D_003FC0C8);
    }
    return D_006EC9E0;
}
