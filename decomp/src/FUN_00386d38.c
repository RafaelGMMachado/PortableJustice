asm(".extern D_003FC130, 8");
extern char D_006EA390[];
extern char D_003D01B0[];
extern char D_003FC130[8];
extern void FUN_00386cf8(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00386d38(void)
{
    if (*(int *)D_006EA390 == 0) {
        FUN_00386cf8();
        FUN_00345c10(D_006EA390, D_003D01B0, D_003FC130);
    }
    return D_006EA390;
}
