extern char D_006EB380[];
extern char D_003D9BC8[];
extern char D_003FC0C8;
void FUN_00381d38(void);
void FUN_00345c10(void *, char *, void *);

void *func_0038E398(void)
{
    if (*(int *)D_006EB380 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EB380, D_003D9BC8, &D_003FC0C8);
    }
    return D_006EB380;
}
