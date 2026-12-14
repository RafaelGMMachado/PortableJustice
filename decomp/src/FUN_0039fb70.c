extern char D_006ECB38[];
extern char D_003ECC60[];
extern char D_003FC290;
void FUN_0039fbd0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039fb70(void)
{
    if (*(int *)D_006ECB38 == 0) {
        FUN_0039fbd0();
        FUN_00345c10(D_006ECB38, D_003ECC60, &D_003FC290);
    }
    return D_006ECB38;
}
