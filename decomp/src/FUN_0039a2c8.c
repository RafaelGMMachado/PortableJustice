extern char D_006EC600[];
extern char D_003E6568[];
extern char D_003FC160;
void FUN_00388640(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039a2c8(void)
{
    if (*(int *)D_006EC600 == 0) {
        FUN_00388640();
        FUN_00345c10(D_006EC600, D_003E6568, &D_003FC160);
    }
    return D_006EC600;
}
