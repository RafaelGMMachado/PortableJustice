extern char D_006EBBE0[];
extern char D_003DFED0[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00392ec8(void)
{
    if (*(int *)D_006EBBE0 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBBE0, D_003DFED0, &D_003FC1B8);
    }
    return D_006EBBE0;
}
