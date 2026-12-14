extern char D_006EB900[];
extern char D_003DDE98[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003916c0(void)
{
    if (*(int *)D_006EB900 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB900, D_003DDE98, &D_003FC1B8);
    }
    return D_006EB900;
}
