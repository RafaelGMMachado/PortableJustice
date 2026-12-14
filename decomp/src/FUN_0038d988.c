extern char D_006EB270[];
extern char D_003D82F8[];
extern char D_003FC140;
void FUN_00388450(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038d988(void)
{
    if (*(int *)D_006EB270 == 0) {
        FUN_00388450();
        FUN_00345c10(D_006EB270, D_003D82F8, &D_003FC140);
    }
    return D_006EB270;
}
