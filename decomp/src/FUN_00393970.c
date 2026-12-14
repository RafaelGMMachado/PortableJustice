extern char D_006EBD20[];
extern char D_003E1200[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393970(void)
{
    if (*(int *)D_006EBD20 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBD20, D_003E1200, &D_003FC1B8);
    }
    return D_006EBD20;
}
