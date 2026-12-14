extern char D_006EB710[];
extern char D_003DCCA0[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003904d8(void)
{
    if (*(int *)D_006EB710 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB710, D_003DCCA0, &D_003FC1B8);
    }
    return D_006EB710;
}
