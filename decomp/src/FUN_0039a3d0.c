extern char D_006EC630[];
extern char D_003E65C0[];
extern char D_003FC170;
void FUN_003886c0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039a3d0(void)
{
    if (*(int *)D_006EC630 == 0) {
        FUN_003886c0();
        FUN_00345c10(D_006EC630, D_003E65C0, &D_003FC170);
    }
    return D_006EC630;
}
