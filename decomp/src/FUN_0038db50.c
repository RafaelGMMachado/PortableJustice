extern char D_006EB2B0[];
extern char D_003D8528[];
extern char D_003FC140;
void FUN_00388450(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038db50(void)
{
    if (*(int *)D_006EB2B0 == 0) {
        FUN_00388450();
        FUN_00345c10(D_006EB2B0, D_003D8528, &D_003FC140);
    }
    return D_006EB2B0;
}
