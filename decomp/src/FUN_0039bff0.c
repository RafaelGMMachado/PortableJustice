asm(".extern D_003FC270, 8");
extern char D_006EC880[];
extern char D_003E9F68[];
extern char D_003FC270[8];
extern void FUN_0039bf10(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_0039bff0(void)
{
    if (*(int *)D_006EC880 == 0) {
        FUN_0039bf10();
        FUN_00345c10(D_006EC880, D_003E9F68, D_003FC270);
    }
    return D_006EC880;
}
