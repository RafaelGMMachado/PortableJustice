extern char D_006EBAB0[];
extern char D_003DF470[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392488(void)
{
    if (*(int *)D_006EBAB0 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBAB0, D_003DF470, &D_003FC1B0);
    }
    return D_006EBAB0;
}
