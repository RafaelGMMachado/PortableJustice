extern char D_006EB880[];
extern char D_003DD9F8[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003912a0(void)
{
    if (*(int *)D_006EB880 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB880, D_003DD9F8, &D_003FC1B8);
    }
    return D_006EB880;
}
