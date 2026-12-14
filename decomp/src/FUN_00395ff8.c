asm(".extern D_003FC200, 8");
extern char D_006EC0C0[];
extern char D_003E4BB0[];
extern char D_003FC200[8];
extern void FUN_00390638(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00395ff8(void)
{
    if (*(int *)D_006EC0C0 == 0) {
        FUN_00390638();
        FUN_00345c10(D_006EC0C0, D_003E4BB0, D_003FC200);
    }
    return D_006EC0C0;
}
