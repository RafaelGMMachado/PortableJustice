extern char D_006EA3C0[];
extern char D_003D1AD0[];
extern char D_003FC140;
void FUN_00388450(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00388048(void)
{
    if (*(int *)D_006EA3C0 == 0) {
        FUN_00388450();
        FUN_00345c10(D_006EA3C0, D_003D1AD0, &D_003FC140);
    }
    return D_006EA3C0;
}
