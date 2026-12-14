asm(".extern D_003FC1C0, 8");
extern char D_006EB180[];
extern char D_003D49A0[];
extern char D_003FC1C0[8];
extern void FUN_0038c610(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_0038c818(void)
{
    if (*(int *)D_006EB180 == 0) {
        FUN_0038c610();
        FUN_00345c10(D_006EB180, D_003D49A0, D_003FC1C0);
    }
    return D_006EB180;
}
