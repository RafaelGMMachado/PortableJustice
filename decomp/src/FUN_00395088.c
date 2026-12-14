extern char D_006EBEC8[];
extern char D_003E3E40[];
extern char D_003FC178;
void FUN_00388700(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00395088(void)
{
    if (*(int *)D_006EBEC8 == 0) {
        FUN_00388700();
        FUN_00345c10(D_006EBEC8, D_003E3E40, &D_003FC178);
    }
    return D_006EBEC8;
}
