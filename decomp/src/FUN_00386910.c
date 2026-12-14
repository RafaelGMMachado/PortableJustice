asm(".extern D_003FC118, 8");
extern char D_006EA370[];
extern char D_003CFF80[];
extern char D_003FC118[8];
extern void FUN_003867e0(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00386910(void)
{
    if (*(int *)D_006EA370 == 0) {
        FUN_003867e0();
        FUN_00345c10(D_006EA370, D_003CFF80, D_003FC118);
    }
    return D_006EA370;
}
