extern char D_006EBC70[];
extern char D_003E04B0[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003933f0(void)
{
    if (*(int *)D_006EBC70 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBC70, D_003E04B0, &D_003FC1B0);
    }
    return D_006EBC70;
}
