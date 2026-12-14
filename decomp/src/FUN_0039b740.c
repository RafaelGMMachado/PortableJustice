asm(".extern D_003FC258, 8");
extern char D_006EC7E0[];
extern char D_003E9948[];
extern char D_003FC258[8];
extern void FUN_0039b700(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_0039b740(void)
{
    if (*(int *)D_006EC7E0 == 0) {
        FUN_0039b700();
        FUN_00345c10(D_006EC7E0, D_003E9948, D_003FC258);
    }
    return D_006EC7E0;
}
