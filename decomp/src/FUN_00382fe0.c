asm(".extern D_003FC0C8, 8");
extern char D_006EA100[];
extern char D_003CB708[];
extern char D_003FC0C8[8];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00382fe0(void)
{
    if (*(int *)D_006EA100 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EA100, D_003CB708, D_003FC0C8);
    }
    return D_006EA100;
}
