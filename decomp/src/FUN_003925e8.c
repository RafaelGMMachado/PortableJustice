extern char D_006EBAE0[];
extern char D_003DF598[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_003925e8(void)
{
    if (*(int *)D_006EBAE0 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBAE0, D_003DF598, &D_003FC1B8);
    }
    return D_006EBAE0;
}
