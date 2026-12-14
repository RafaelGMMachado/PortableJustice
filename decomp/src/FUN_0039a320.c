extern char D_006EC610[];
extern char D_003E6580[];
extern char D_003FC168;
void FUN_00388680(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039a320(void)
{
    if (*(int *)D_006EC610 == 0) {
        FUN_00388680();
        FUN_00345c10(D_006EC610, D_003E6580, &D_003FC168);
    }
    return D_006EC610;
}
