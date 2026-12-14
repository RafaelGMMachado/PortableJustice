asm(".extern D_003FC118, 8");
extern char D_006EA360[];
extern char D_003CFF68[];
extern char D_003FC118[8];
extern void FUN_003867e0(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_003868c0(void)
{
    if (*(int *)D_006EA360 == 0) {
        FUN_003867e0();
        FUN_00345c10(D_006EA360, D_003CFF68, D_003FC118);
    }
    return D_006EA360;
}
