extern char D_006EBBD0[];
extern char D_003DFEB8[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392e70(void)
{
    if (*(int *)D_006EBBD0 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBBD0, D_003DFEB8, &D_003FC1B0);
    }
    return D_006EBBD0;
}
