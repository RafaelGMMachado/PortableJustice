extern char D_006E9C88[];
extern char D_003D1D10[];
extern char D_003FC158;
void FUN_00388600(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003887f0(void)
{
    if (*(int *)D_006E9C88 == 0) {
        FUN_00388600();
        FUN_00345c10(D_006E9C88, D_003D1D10, &D_003FC158);
    }
    return D_006E9C88;
}
