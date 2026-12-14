extern char D_006EB200[];
extern char D_003D7EC0[];
extern char D_003FC140;
void FUN_00388450(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038d708(void)
{
    if (*(int *)D_006EB200 == 0) {
        FUN_00388450();
        FUN_00345c10(D_006EB200, D_003D7EC0, &D_003FC140);
    }
    return D_006EB200;
}
