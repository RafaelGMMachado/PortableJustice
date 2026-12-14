extern char D_006EBC60[];
extern char D_003E03D8[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393340(void)
{
    if (*(int *)D_006EBC60 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBC60, D_003E03D8, &D_003FC1B8);
    }
    return D_006EBC60;
}
