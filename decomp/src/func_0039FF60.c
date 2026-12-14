extern char D_006ECB88[];
extern char D_003EF2B0[];
extern char D_003FC290;
void FUN_0039fbd0(void);
void FUN_00345c10(void *, char *, void *);

void *func_0039FF60(void)
{
    if (*(int *)D_006ECB88 == 0) {
        FUN_0039fbd0();
        FUN_00345c10(D_006ECB88, D_003EF2B0, &D_003FC290);
    }
    return D_006ECB88;
}
