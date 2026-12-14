extern char D_006EBD00[];
extern char D_003E0F48[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393868(void)
{
    if (*(int *)D_006EBD00 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBD00, D_003E0F48, &D_003FC1B8);
    }
    return D_006EBD00;
}
