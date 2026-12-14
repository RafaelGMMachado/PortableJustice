asm(".extern D_003FC200, 8");
extern char D_006EC0D0[];
extern char D_003E4BC8[];
extern char D_003FC200[8];
extern void FUN_00390638(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00396048(void)
{
    if (*(int *)D_006EC0D0 == 0) {
        FUN_00390638();
        FUN_00345c10(D_006EC0D0, D_003E4BC8, D_003FC200);
    }
    return D_006EC0D0;
}
