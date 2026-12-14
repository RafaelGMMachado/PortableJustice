extern char D_006EBC10[];
extern char D_003E0148[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003930d8(void)
{
    if (*(int *)D_006EBC10 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBC10, D_003E0148, &D_003FC1B0);
    }
    return D_006EBC10;
}
