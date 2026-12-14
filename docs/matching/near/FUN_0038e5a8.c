extern char D_006EB3E0[];
extern char D_003D9C68[];
extern char D_003FC0C8[];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);
void *FUN_0038e5a8(void)
{
    char *p = D_006EB3E0;
    if (*(int *)p == 0) {
        FUN_00381d38();
        FUN_00345c10(p, D_003D9C68, D_003FC0C8);
    }
    return p;
}
