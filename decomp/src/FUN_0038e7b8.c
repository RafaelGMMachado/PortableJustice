extern char D_006EB440[];
extern char D_003D9D18[];
extern char D_003FC0C8;
void FUN_00381d38(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038e7b8(void)
{
    if (*(int *)D_006EB440 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EB440, D_003D9D18, &D_003FC0C8);
    }
    return D_006EB440;
}
