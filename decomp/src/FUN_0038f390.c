extern char D_006EB580[];
extern char D_003DBB50[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038f390(void)
{
    if (*(int *)D_006EB580 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB580, D_003DBB50, &D_003FC1B8);
    }
    return D_006EB580;
}
