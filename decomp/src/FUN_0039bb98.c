extern char D_006EC850[];
extern char D_003E9BE0[];
extern char D_003E9BF8[];
void FUN_0039bbf8(void);
void *FUN_003887f0(void);
void FUN_00345be8(void *, char *, char *, int);

void *FUN_0039bb98(void)
{
    if (*(int *)D_006EC850 == 0) {
        FUN_0039bbf8();
        FUN_003887f0();
        FUN_00345be8(D_006EC850, D_003E9BE0, D_003E9BF8, 2);
    }
    return D_006EC850;
}
