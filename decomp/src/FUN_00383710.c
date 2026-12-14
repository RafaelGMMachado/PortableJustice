asm(".extern D_003FC0C8, 8");
extern char D_006EA270[];
extern char D_003CB928[];
extern char D_003FC0C8[8];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00383710(void)
{
    if (*(int *)D_006EA270 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EA270, D_003CB928, D_003FC0C8);
    }
    return D_006EA270;
}
