extern char D_006EBDB0[];
extern char D_003E2ED8[];
extern char D_003FC180;
void FUN_00388770(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393ee8(void)
{
    if (*(int *)D_006EBDB0 == 0) {
        FUN_00388770();
        FUN_00345c10(D_006EBDB0, D_003E2ED8, &D_003FC180);
    }
    return D_006EBDB0;
}
