extern char D_006EB4C0[];
extern char D_003DADD0[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038ed58(void)
{
    if (*(int *)D_006EB4C0 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB4C0, D_003DADD0, &D_003FC1B8);
    }
    return D_006EB4C0;
}
