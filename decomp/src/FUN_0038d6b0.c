extern char D_006EB1F0[];
extern char D_003D7D98[];
extern char D_003FC140;
void FUN_00388450(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038d6b0(void)
{
    if (*(int *)D_006EB1F0 == 0) {
        FUN_00388450();
        FUN_00345c10(D_006EB1F0, D_003D7D98, &D_003FC140);
    }
    return D_006EB1F0;
}
