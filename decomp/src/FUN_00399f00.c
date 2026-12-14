extern char D_006EC550[];
extern char D_003E6458[];
extern char D_003FC178;
void FUN_00388700(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00399f00(void)
{
    if (*(int *)D_006EC550 == 0) {
        FUN_00388700();
        FUN_00345c10(D_006EC550, D_003E6458, &D_003FC178);
    }
    return D_006EC550;
}
