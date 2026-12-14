extern char D_006EB170[];
extern char D_003D48F8[];
extern char D_003FC0E8;
void FUN_003864e8(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038c700(void)
{
    if (*(int *)D_006EB170 == 0) {
        FUN_003864e8();
        FUN_00345c10(D_006EB170, D_003D48F8, &D_003FC0E8);
    }
    return D_006EB170;
}
