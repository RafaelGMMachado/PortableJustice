extern char D_006EB300[];
extern char D_003D8930[];
extern char D_003FC1E0;
void FUN_0038dfd0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038ddb8(void)
{
    if (*(int *)D_006EB300 == 0) {
        FUN_0038dfd0();
        FUN_00345c10(D_006EB300, D_003D8930, &D_003FC1E0);
    }
    return D_006EB300;
}
