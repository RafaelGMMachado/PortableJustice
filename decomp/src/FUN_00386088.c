asm(".extern D_003FC0E0, 8");
extern char D_006EA328[];
extern char D_003CDA60[];
extern char D_003FC0E0[8];
extern void FUN_00385eb0(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00386088(void)
{
    if (*(int *)D_006EA328 == 0) {
        FUN_00385eb0();
        FUN_00345c10(D_006EA328, D_003CDA60, D_003FC0E0);
    }
    return D_006EA328;
}
