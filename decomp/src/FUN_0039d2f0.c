asm(".extern D_003FC288, 8");
extern char D_006EC9C0[];
extern char D_003EAB48[];
extern char D_003FC288[8];
extern void FUN_0039d120(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_0039d2f0(void)
{
    if (*(int *)D_006EC9C0 == 0) {
        FUN_0039d120();
        FUN_00345c10(D_006EC9C0, D_003EAB48, D_003FC288);
    }
    return D_006EC9C0;
}
