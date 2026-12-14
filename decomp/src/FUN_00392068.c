extern char D_006EBA30[];
extern char D_003DEBF0[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392068(void)
{
    if (*(int *)D_006EBA30 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBA30, D_003DEBF0, &D_003FC1B0);
    }
    return D_006EBA30;
}
