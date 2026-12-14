extern char D_006EB460[];
extern char D_003D9D58[];
extern char D_003FC0C8;
void FUN_00381d38(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038e868(void)
{
    if (*(int *)D_006EB460 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EB460, D_003D9D58, &D_003FC0C8);
    }
    return D_006EB460;
}
