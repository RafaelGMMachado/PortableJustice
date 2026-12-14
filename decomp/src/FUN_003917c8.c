extern char D_006EB920[];
extern char D_003DE028[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003917c8(void)
{
    if (*(int *)D_006EB920 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB920, D_003DE028, &D_003FC1B8);
    }
    return D_006EB920;
}
