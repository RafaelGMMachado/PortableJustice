extern char D_006EB260[];
extern char D_003D8228[];
extern char D_003FC140;
void FUN_00388450(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038d928(void)
{
    if (*(int *)D_006EB260 == 0) {
        FUN_00388450();
        FUN_00345c10(D_006EB260, D_003D8228, &D_003FC140);
    }
    return D_006EB260;
}
