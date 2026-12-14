extern char D_006EB2A0[];
extern char D_003D84D0[];
extern char D_003FC140;
void FUN_00388450(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038daf0(void)
{
    if (*(int *)D_006EB2A0 == 0) {
        FUN_00388450();
        FUN_00345c10(D_006EB2A0, D_003D84D0, &D_003FC140);
    }
    return D_006EB2A0;
}
