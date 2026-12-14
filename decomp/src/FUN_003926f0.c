extern char D_006EBB00[];
extern char D_003DF6D8[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003926f0(void)
{
    if (*(int *)D_006EBB00 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBB00, D_003DF6D8, &D_003FC1B8);
    }
    return D_006EBB00;
}
