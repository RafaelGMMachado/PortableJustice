extern char D_006EA3F0[];
extern char D_003D2B08[];
extern char D_003FC1A0;
void FUN_0038abe0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038ab28(void)
{
    if (*(int *)D_006EA3F0 == 0) {
        FUN_0038abe0();
        FUN_00345c10(D_006EA3F0, D_003D2B08, &D_003FC1A0);
    }
    return D_006EA3F0;
}
