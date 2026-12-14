extern char D_006EB4D0[];
extern char D_003DB320[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038ee08(void)
{
    if (*(int *)D_006EB4D0 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB4D0, D_003DB320, &D_003FC1B0);
    }
    return D_006EB4D0;
}
