extern char D_006EBC40[];
extern char D_003E02D8[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393238(void)
{
    if (*(int *)D_006EBC40 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBC40, D_003E02D8, &D_003FC1B8);
    }
    return D_006EBC40;
}
