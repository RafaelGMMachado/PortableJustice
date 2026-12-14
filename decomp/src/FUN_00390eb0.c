extern char D_006EB820[];
extern char D_003DD680[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00390eb0(void)
{
    if (*(int *)D_006EB820 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB820, D_003DD680, &D_003FC1B8);
    }
    return D_006EB820;
}
