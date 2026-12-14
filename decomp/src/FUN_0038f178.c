extern char D_006EB540[];
extern char D_003DB898[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038f178(void)
{
    if (*(int *)D_006EB540 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EB540, D_003DB898, &D_003FC1B8);
    }
    return D_006EB540;
}
