extern char D_006ECB68[];
extern char D_003EF1E8[];
extern char D_003FC290;
void FUN_0039fbd0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039fe98(void)
{
    if (*(int *)D_006ECB68 == 0) {
        FUN_0039fbd0();
        FUN_00345c10(D_006ECB68, D_003EF1E8, &D_003FC290);
    }
    return D_006ECB68;
}
