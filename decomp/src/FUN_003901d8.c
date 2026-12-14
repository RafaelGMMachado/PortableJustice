extern char D_006EB6D0[];
extern char D_003DCB18[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003901d8(void)
{
    if (*(int *)D_006EB6D0 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB6D0, D_003DCB18, &D_003FC1B8);
    }
    return D_006EB6D0;
}
