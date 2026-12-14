extern char D_006EB960[];
extern char D_003DE348[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00391a30(void)
{
    if (*(int *)D_006EB960 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB960, D_003DE348, &D_003FC1B8);
    }
    return D_006EB960;
}
