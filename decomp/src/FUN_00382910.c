asm(".extern D_003FC0C8, 8");
extern char D_006E9FB0[];
extern char D_003CB4C8[];
extern char D_003FC0C8[8];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00382910(void)
{
    if (*(int *)D_006E9FB0 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006E9FB0, D_003CB4C8, D_003FC0C8);
    }
    return D_006E9FB0;
}
