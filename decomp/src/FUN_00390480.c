extern char D_006EB700[];
extern char D_003DCC90[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00390480(void)
{
    if (*(int *)D_006EB700 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB700, D_003DCC90, &D_003FC1B0);
    }
    return D_006EB700;
}
