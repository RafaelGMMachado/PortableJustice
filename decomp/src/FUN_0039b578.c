extern char D_006EC7C0[];
extern char D_003E9540[];
extern char D_003FC250;
void FUN_0039b2e8(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039b578(void)
{
    if (*(int *)D_006EC7C0 == 0) {
        FUN_0039b2e8();
        FUN_00345c10(D_006EC7C0, D_003E9540, &D_003FC250);
    }
    return D_006EC7C0;
}
