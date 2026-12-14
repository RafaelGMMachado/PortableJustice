extern char D_006EBA60[];
extern char D_003DEE18[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003921c8(void)
{
    if (*(int *)D_006EBA60 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBA60, D_003DEE18, &D_003FC1B8);
    }
    return D_006EBA60;
}
