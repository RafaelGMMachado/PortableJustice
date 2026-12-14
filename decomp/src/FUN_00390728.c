extern char D_006EB750[];
extern char D_003DCEF0[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00390728(void)
{
    if (*(int *)D_006EB750 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB750, D_003DCEF0, &D_003FC1B8);
    }
    return D_006EB750;
}
