extern char D_006EBD70[];
extern char D_003E2DC0[];
extern char D_003FC0C8;
void FUN_00381d38(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393d68(void)
{
    if (*(int *)D_006EBD70 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EBD70, D_003E2DC0, &D_003FC0C8);
    }
    return D_006EBD70;
}
