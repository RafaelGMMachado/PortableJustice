extern char D_006EB620[];
extern char D_003DC290[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038fa18(void)
{
    if (*(int *)D_006EB620 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB620, D_003DC290, &D_003FC1B0);
    }
    return D_006EB620;
}
