asm(".extern D_003FC200, 8");
extern char D_006EC180[];
extern char D_003E4D20[];
extern char D_003FC200[8];
extern void FUN_00390638(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_003963b8(void)
{
    if (*(int *)D_006EC180 == 0) {
        FUN_00390638();
        FUN_00345c10(D_006EC180, D_003E4D20, D_003FC200);
    }
    return D_006EC180;
}
