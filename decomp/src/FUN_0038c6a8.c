extern char D_006EB160[];
extern char D_003D48E8[];
extern char D_003FC0E8;
void FUN_003864e8(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038c6a8(void)
{
    if (*(int *)D_006EB160 == 0) {
        FUN_003864e8();
        FUN_00345c10(D_006EB160, D_003D48E8, &D_003FC0E8);
    }
    return D_006EB160;
}
