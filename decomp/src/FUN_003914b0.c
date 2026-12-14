extern char D_006EB8C0[];
extern char D_003DDCA8[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003914b0(void)
{
    if (*(int *)D_006EB8C0 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB8C0, D_003DDCA8, &D_003FC1B8);
    }
    return D_006EB8C0;
}
