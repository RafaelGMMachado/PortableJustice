extern char D_006EBDE0[];
extern char D_003E2F20[];
extern char D_003FC150;
void FUN_00388410(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393ff0(void)
{
    if (*(int *)D_006EBDE0 == 0) {
        FUN_00388410();
        FUN_00345c10(D_006EBDE0, D_003E2F20, &D_003FC150);
    }
    return D_006EBDE0;
}
