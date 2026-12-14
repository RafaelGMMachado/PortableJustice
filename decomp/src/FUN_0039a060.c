extern char D_006EC590[];
extern char D_003E64B0[];
extern char D_003FC218;
void FUN_00395718(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039a060(void)
{
    if (*(int *)D_006EC590 == 0) {
        FUN_00395718();
        FUN_00345c10(D_006EC590, D_003E64B0, &D_003FC218);
    }
    return D_006EC590;
}
