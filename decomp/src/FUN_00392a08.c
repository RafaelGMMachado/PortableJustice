extern char D_006EBB50[];
extern char D_003DFA08[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392a08(void)
{
    if (*(int *)D_006EBB50 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EBB50, D_003DFA08, &D_003FC1B0);
    }
    return D_006EBB50;
}
