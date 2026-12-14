asm(".extern D_003FC0C8, 8");
extern char D_006EA120[];
extern char D_003CB730[];
extern char D_003FC0C8[8];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00383080(void)
{
    if (*(int *)D_006EA120 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EA120, D_003CB730, D_003FC0C8);
    }
    return D_006EA120;
}
