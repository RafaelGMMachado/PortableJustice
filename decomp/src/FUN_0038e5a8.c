extern char D_006EB3E0[];
extern char D_003D9C68[];
extern char D_003FC0C8;
void FUN_00381d38(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038e5a8(void)
{
    if (*(int *)D_006EB3E0 == 0) {
        FUN_00381d38();
        FUN_00345c10(D_006EB3E0, D_003D9C68, &D_003FC0C8);
    }
    return D_006EB3E0;
}
