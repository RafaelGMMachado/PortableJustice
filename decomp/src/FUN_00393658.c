extern char D_006EBCC0[];
extern char D_003E07C0[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393658(void)
{
    if (*(int *)D_006EBCC0 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBCC0, D_003E07C0, &D_003FC1B8);
    }
    return D_006EBCC0;
}
