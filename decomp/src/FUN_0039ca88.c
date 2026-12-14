extern char D_006EC960[];
extern char D_003EA8B8[];
extern char D_003FC0C8;
void FUN_00381d38(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039ca88(void)
{
    if (*(int *)D_006EC960 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EC960, D_003EA8B8, &D_003FC0C8);
    }
    return D_006EC960;
}
