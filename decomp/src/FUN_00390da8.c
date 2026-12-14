extern char D_006EB800[];
extern char D_003DD498[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00390da8(void)
{
    if (*(int *)D_006EB800 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB800, D_003DD498, &D_003FC1B8);
    }
    return D_006EB800;
}
