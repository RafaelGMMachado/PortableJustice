extern char D_006EB6A0[];
extern char D_003DC7E8[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00390078(void)
{
    if (*(int *)D_006EB6A0 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB6A0, D_003DC7E8, &D_003FC1B0);
    }
    return D_006EB6A0;
}
