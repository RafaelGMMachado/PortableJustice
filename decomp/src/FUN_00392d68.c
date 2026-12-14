extern char D_006EBBB0[];
extern char D_003DFD58[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392d68(void)
{
    if (*(int *)D_006EBBB0 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBBB0, D_003DFD58, &D_003FC1B0);
    }
    return D_006EBBB0;
}
