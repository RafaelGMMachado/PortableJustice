asm(".extern D_003FC288, 8");
extern char D_006EC970[];
extern char D_003EAA78[];
extern char D_003FC288[8];
extern void FUN_0039d120(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_0039d160(void)
{
    if (*(int *)D_006EC970 == 0) {
        FUN_0039d120();
        FUN_00345c10(D_006EC970, D_003EAA78, D_003FC288);
    }
    return D_006EC970;
}
