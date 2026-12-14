extern char D_006EBF68[];
extern char D_003E3F08[];
extern char D_003FC168;
void FUN_00388680(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003953f8(void)
{
    if (*(int *)D_006EBF68 == 0) {
        FUN_00388680();
        FUN_00345c10(D_006EBF68, D_003E3F08, &D_003FC168);
    }
    return D_006EBF68;
}
