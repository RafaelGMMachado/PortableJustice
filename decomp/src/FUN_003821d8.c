asm(".extern D_003FC0C8, 8");
extern char D_006E9E38[];
extern char D_003CB288[];
extern char D_003FC0C8[8];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_003821d8(void)
{
    if (*(int *)D_006E9E38 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006E9E38, D_003CB288, D_003FC0C8);
    }
    return D_006E9E38;
}
