extern char D_006EBA00[];
extern char D_003DE8C8[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00391ea8(void)
{
    if (*(int *)D_006EBA00 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBA00, D_003DE8C8, &D_003FC1B8);
    }
    return D_006EBA00;
}
