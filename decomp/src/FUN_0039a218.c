extern char D_006EC5E0[];
extern char D_003E6538[];
extern char D_003FC160;
void FUN_00388640(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039a218(void)
{
    if (*(int *)D_006EC5E0 == 0) {
        FUN_00388640();
        FUN_00345c10(D_006EC5E0, D_003E6538, &D_003FC160);
    }
    return D_006EC5E0;
}
