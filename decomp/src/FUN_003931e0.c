extern char D_006EBC30[];
extern char D_003E02C0[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003931e0(void)
{
    if (*(int *)D_006EBC30 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBC30, D_003E02C0, &D_003FC1B0);
    }
    return D_006EBC30;
}
