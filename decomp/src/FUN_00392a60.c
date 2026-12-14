extern char D_006EBB60[];
extern char D_003DFA20[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392a60(void)
{
    if (*(int *)D_006EBB60 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBB60, D_003DFA20, &D_003FC1B8);
    }
    return D_006EBB60;
}
