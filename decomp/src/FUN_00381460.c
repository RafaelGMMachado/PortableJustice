extern char D_006E9CE8[];
extern char D_003CA4D0[];
extern char D_003FC0C8;
void FUN_00381d38(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00381460(void)
{
    if (*(int *)D_006E9CE8 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006E9CE8, D_003CA4D0, &D_003FC0C8);
    }
    return D_006E9CE8;
}
