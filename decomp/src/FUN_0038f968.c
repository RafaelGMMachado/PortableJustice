extern char D_006EB610[];
extern char D_003DC140[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038f968(void)
{
    if (*(int *)D_006EB610 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB610, D_003DC140, &D_003FC1B8);
    }
    return D_006EB610;
}
