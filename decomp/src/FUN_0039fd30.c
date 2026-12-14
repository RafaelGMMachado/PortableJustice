extern char D_006ECB48[];
extern char D_003FA108[];
extern char D_003FC290;
void FUN_0039fbd0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039fd30(void)
{
    if (*(int *)D_006ECB48 == 0) {
        FUN_0039fbd0();
        FUN_00345c10(D_006ECB48, D_003FA108, &D_003FC290);
    }
    return D_006ECB48;
}
