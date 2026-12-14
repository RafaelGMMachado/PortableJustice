extern char D_006EC830[];
extern char D_003E9A10[];
extern char D_003FC250;
void FUN_0039b2e8(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039b8d0(void)
{
    if (*(int *)D_006EC830 == 0) {
        FUN_0039b2e8();
        FUN_00345c10(D_006EC830, D_003E9A10, &D_003FC250);
    }
    return D_006EC830;
}
