asm(".extern D_003FC1F8, 8");
extern char D_006EB470[];
extern char D_003DA970[];
extern char D_003FC1F8[8];
extern void FUN_0038e998(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_0038e9d8(void)
{
    if (*(int *)D_006EB470 == 0) {
        FUN_0038e998();
        FUN_00345c10(D_006EB470, D_003DA970, D_003FC1F8);
    }
    return D_006EB470;
}
