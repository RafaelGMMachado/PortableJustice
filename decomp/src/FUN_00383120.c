asm(".extern D_003FC0C8, 8");
extern char D_006EA140[];
extern char D_003CB768[];
extern char D_003FC0C8[8];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00383120(void)
{
    if (*(int *)D_006EA140 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EA140, D_003CB768, D_003FC0C8);
    }
    return D_006EA140;
}
