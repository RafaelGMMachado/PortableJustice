extern char D_006EB840[];
extern char D_003DD7A0[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00390fe8(void)
{
    if (*(int *)D_006EB840 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB840, D_003DD7A0, &D_003FC1B8);
    }
    return D_006EB840;
}
