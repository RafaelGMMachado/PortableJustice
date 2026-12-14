extern char D_006EB420[];
extern char D_003D9CE0[];
extern char D_003FC0C8;
void FUN_00381d38(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038e708(void)
{
    if (*(int *)D_006EB420 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EB420, D_003D9CE0, &D_003FC0C8);
    }
    return D_006EB420;
}
