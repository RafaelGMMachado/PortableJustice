extern char D_006EC760[];
extern char D_003E9118[];
extern char D_003E9128[];
void FUN_0039b1c0(void);
void *FUN_003887f0(void);
void FUN_00345be8(void *, char *, char *, int);

void *FUN_0039b160(void)
{
    if (*(int *)D_006EC760 == 0) {
        FUN_0039b1c0();
        FUN_003887f0();
        FUN_00345be8(D_006EC760, D_003E9118, D_003E9128, 2);
    }
    return D_006EC760;
}
