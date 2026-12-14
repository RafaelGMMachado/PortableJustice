asm(".extern D_003FC0C8, 8");
extern char D_006E9DF8[];
extern char D_003CB218[];
extern char D_003FC0C8[8];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_003820e8(void)
{
    if (*(int *)D_006E9DF8 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006E9DF8, D_003CB218, D_003FC0C8);
    }
    return D_006E9DF8;
}
