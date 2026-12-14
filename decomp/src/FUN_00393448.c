extern char D_006EBC80[];
extern char D_003E04C8[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393448(void)
{
    if (*(int *)D_006EBC80 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBC80, D_003E04C8, &D_003FC1B8);
    }
    return D_006EBC80;
}
