extern char D_006EC780[];
extern char D_003E9228[];
extern char D_003FC250;
void FUN_0039b2e8(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039b390(void)
{
    if (*(int *)D_006EC780 == 0) {
        FUN_0039b2e8();
        FUN_00345c10(D_006EC780, D_003E9228, &D_003FC250);
    }
    return D_006EC780;
}
