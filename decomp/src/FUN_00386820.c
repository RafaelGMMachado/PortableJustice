asm(".extern D_003FC118, 8");
extern char D_006EA340[];
extern char D_003CFF38[];
extern char D_003FC118[8];
extern void FUN_003867e0(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00386820(void)
{
    if (*(int *)D_006EA340 == 0) {
        FUN_003867e0();
        FUN_00345c10(D_006EA340, D_003CFF38, D_003FC118);
    }
    return D_006EA340;
}
