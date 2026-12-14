extern char D_006ECB58[];
extern char D_003FA7D8[];
extern char D_003FC290;
void FUN_0039fbd0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039fe10(void)
{
    if (*(int *)D_006ECB58 == 0) {
        FUN_0039fbd0();
        FUN_00345c10(D_006ECB58, D_003FA7D8, &D_003FC290);
    }
    return D_006ECB58;
}
