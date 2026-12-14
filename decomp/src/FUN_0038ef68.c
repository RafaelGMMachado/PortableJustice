extern char D_006EB500[];
extern char D_003DB5E0[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038ef68(void)
{
    if (*(int *)D_006EB500 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB500, D_003DB5E0, &D_003FC1B8);
    }
    return D_006EB500;
}
