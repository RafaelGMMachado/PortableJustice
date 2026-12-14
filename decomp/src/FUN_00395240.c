extern char D_006EBF18[];
extern char D_003E3EA8[];
extern char D_003FC220;
void FUN_00395758(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00395240(void)
{
    if (*(int *)D_006EBF18 == 0) {
        FUN_00395758();
        FUN_00345c10(D_006EBF18, D_003E3EA8, &D_003FC220);
    }
    return D_006EBF18;
}
