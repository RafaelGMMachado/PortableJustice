extern char D_006EBC00[];
extern char D_003E0048[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392fd0(void)
{
    if (*(int *)D_006EBC00 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBC00, D_003E0048, &D_003FC1B8);
    }
    return D_006EBC00;
}
