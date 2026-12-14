extern char D_006EB780[];
extern char D_003DD0F8[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003908e0(void)
{
    if (*(int *)D_006EB780 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB780, D_003DD0F8, &D_003FC1B0);
    }
    return D_006EB780;
}
