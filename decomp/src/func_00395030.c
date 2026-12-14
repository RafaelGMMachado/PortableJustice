extern char D_006EBEB8[];
extern char D_003E3E30[];
extern char D_003FC180;
void FUN_00388770(void);
void FUN_00345c10(void *, char *, void *);

void *func_00395030(void)
{
    if (*(int *)D_006EBEB8 == 0) {
        FUN_00388770();
        FUN_00345c10(D_006EBEB8, D_003E3E30, &D_003FC180);
    }
    return D_006EBEB8;
}
