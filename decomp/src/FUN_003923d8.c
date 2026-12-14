extern char D_006EBAA0[];
extern char D_003DF288[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003923d8(void)
{
    if (*(int *)D_006EBAA0 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBAA0, D_003DF288, &D_003FC1B8);
    }
    return D_006EBAA0;
}
