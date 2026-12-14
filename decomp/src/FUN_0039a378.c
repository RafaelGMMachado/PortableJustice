extern char D_006EC620[];
extern char D_003E65A8[];
extern char D_003FC230;
void FUN_003957d8(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039a378(void)
{
    if (*(int *)D_006EC620 == 0) {
        FUN_003957d8();
        FUN_00345c10(D_006EC620, D_003E65A8, &D_003FC230);
    }
    return D_006EC620;
}
