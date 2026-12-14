extern char D_006EA318[];
extern char D_003CD9A0[];
extern char D_003FC0E8;
void FUN_003864e8(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00385ef0(void)
{
    if (*(int *)D_006EA318 == 0) {
        FUN_003864e8();
        FUN_00345c10(D_006EA318, D_003CD9A0, &D_003FC0E8);
    }
    return D_006EA318;
}
