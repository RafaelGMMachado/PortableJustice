asm(".extern D_003FC200, 8");
extern char D_006EC028[];
extern char D_003E4AA8[];
extern char D_003FC200[8];
extern void FUN_00390638(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00395d28(void)
{
    if (*(int *)D_006EC028 == 0) {
        FUN_00390638();
        FUN_00345c10(D_006EC028, D_003E4AA8, D_003FC200);
    }
    return D_006EC028;
}
