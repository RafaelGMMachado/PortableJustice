extern char D_006EBED8[];
extern char D_003E3E58[];
extern char D_003FC210;
void FUN_003956d8(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003950e0(void)
{
    if (*(int *)D_006EBED8 == 0) {
        FUN_003956d8();
        FUN_00345c10(D_006EBED8, D_003E3E58, &D_003FC210);
    }
    return D_006EBED8;
}
