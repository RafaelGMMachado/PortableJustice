asm(".extern D_003FC270, 8");
extern char D_006EC870[];
extern char D_003E9F40[];
extern char D_003FC270[8];
extern void FUN_0039bf10(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_0039bfa0(void)
{
    if (*(int *)D_006EC870 == 0) {
        FUN_0039bf10();
        FUN_00345c10(D_006EC870, D_003E9F40, D_003FC270);
    }
    return D_006EC870;
}
