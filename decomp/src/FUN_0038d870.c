extern char D_006EB240[];
extern char D_003D8188[];
extern char D_003FC140;
void FUN_00388450(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038d870(void)
{
    if (*(int *)D_006EB240 == 0) {
        FUN_00388450();
        FUN_00345c10(D_006EB240, D_003D8188, &D_003FC140);
    }
    return D_006EB240;
}
