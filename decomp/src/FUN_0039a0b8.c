extern char D_006EC5A0[];
extern char D_003E64D0[];
extern char D_003FC220;
void FUN_00395758(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039a0b8(void)
{
    if (*(int *)D_006EC5A0 == 0) {
        FUN_00395758();
        FUN_00345c10(D_006EC5A0, D_003E64D0, &D_003FC220);
    }
    return D_006EC5A0;
}
