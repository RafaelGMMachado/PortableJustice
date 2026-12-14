extern char D_006EBEF8[];
extern char D_003E3E78[];
extern char D_003FC188;
void FUN_003887b0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00395190(void)
{
    if (*(int *)D_006EBEF8 == 0) {
        FUN_003887b0();
        FUN_00345c10(D_006EBEF8, D_003E3E78, &D_003FC188);
    }
    return D_006EBEF8;
}
