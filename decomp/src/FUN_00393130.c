extern char D_006EBC20[];
extern char D_003E0160[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393130(void)
{
    if (*(int *)D_006EBC20 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBC20, D_003E0160, &D_003FC1B8);
    }
    return D_006EBC20;
}
