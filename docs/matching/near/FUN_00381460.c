extern char D_006E9CE8[];
extern char D_003CA4D0[];
extern char D_003FC0C8[];
extern void FUN_00381d38(void);
extern void FUN_00345c10(void *, char *, void *);
void *FUN_00381460(void)
{
    char *p = D_006E9CE8;
    if (*(int *)p == 0) {
        FUN_00381d38();
        FUN_00345c10(p, D_003CA4D0, D_003FC0C8);
    }
    return p;
}
