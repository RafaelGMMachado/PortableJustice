extern char D_006EC840[];
extern char D_003E9AA8[];
extern char D_003FC250;
void FUN_0039b2e8(void);
void FUN_00345c10(void *, char *, void *);

void *func_0039BB40(void)
{
    if (*(int *)D_006EC840 == 0) {
        FUN_0039b2e8();
        FUN_00345c10(D_006EC840, D_003E9AA8, &D_003FC250);
    }
    return D_006EC840;
}
