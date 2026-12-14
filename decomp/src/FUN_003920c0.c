extern char D_006EBA40[];
extern char D_003DEC00[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003920c0(void)
{
    if (*(int *)D_006EBA40 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBA40, D_003DEC00, &D_003FC1B8);
    }
    return D_006EBA40;
}
