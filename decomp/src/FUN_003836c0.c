asm(".extern D_003FC0C8, 8");
extern char D_006EA260[];
extern char D_003CB910[];
extern char D_003FC0C8[8];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_003836c0(void)
{
    if (*(int *)D_006EA260 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EA260, D_003CB910, D_003FC0C8);
    }
    return D_006EA260;
}
