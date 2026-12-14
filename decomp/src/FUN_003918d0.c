extern char D_006EB940[];
extern char D_003DE178[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003918d0(void)
{
    if (*(int *)D_006EB940 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB940, D_003DE178, &D_003FC1B8);
    }
    return D_006EB940;
}
