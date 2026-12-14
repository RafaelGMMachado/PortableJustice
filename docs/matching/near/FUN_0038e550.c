extern char D_006EB3D0[];
extern char D_003D9C50[];
extern char D_003FC0C8[];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);
void *FUN_0038e550(void)
{
    char *p = D_006EB3D0;
    if (*(int *)p == 0) {
        FUN_00381d38();
        FUN_00345c10(p, D_003D9C50, D_003FC0C8);
    }
    return p;
}
