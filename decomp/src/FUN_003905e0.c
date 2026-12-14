extern char D_006EB730[];
extern char D_003DCDC0[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003905e0(void)
{
    if (*(int *)D_006EB730 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB730, D_003DCDC0, &D_003FC1B8);
    }
    return D_006EB730;
}
