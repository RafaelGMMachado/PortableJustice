extern char D_006EBAC0[];
extern char D_003DF488[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003924e0(void)
{
    if (*(int *)D_006EBAC0 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBAC0, D_003DF488, &D_003FC1B8);
    }
    return D_006EBAC0;
}
