extern char D_006EB2E0[];
extern char D_003D8758[];
extern char D_003FC140;
void FUN_00388450(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038dd08(void)
{
    if (*(int *)D_006EB2E0 == 0) {
        FUN_00388450();
        FUN_00345c10(D_006EB2E0, D_003D8758, &D_003FC140);
    }
    return D_006EB2E0;
}
