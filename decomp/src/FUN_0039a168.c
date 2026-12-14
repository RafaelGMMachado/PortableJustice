extern char D_006EC5C0[];
extern char D_003E6500[];
extern char D_003FC208;
void FUN_00394648(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039a168(void)
{
    if (*(int *)D_006EC5C0 == 0) {
        FUN_00394648();
        FUN_00345c10(D_006EC5C0, D_003E6500, &D_003FC208);
    }
    return D_006EC5C0;
}
