asm(".extern D_003FC0C8, 8");
extern char D_006EA170[];
extern char D_003CB7A8[];
extern char D_003FC0C8[8];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00383210(void)
{
    if (*(int *)D_006EA170 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EA170, D_003CB7A8, D_003FC0C8);
    }
    return D_006EA170;
}
