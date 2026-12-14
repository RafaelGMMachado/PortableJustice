extern char D_006EBCE0[];
extern char D_003E09D8[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393760(void)
{
    if (*(int *)D_006EBCE0 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBCE0, D_003E09D8, &D_003FC1B8);
    }
    return D_006EBCE0;
}
