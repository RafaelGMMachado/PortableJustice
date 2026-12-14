extern char D_006EBCA0[];
extern char D_003E06A0[];
extern char D_003FC1B8;
void FUN_0038acb0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00393550(void)
{
    if (*(int *)D_006EBCA0 == 0) {
        FUN_0038acb0();
        FUN_00345c10(D_006EBCA0, D_003E06A0, &D_003FC1B8);
    }
    return D_006EBCA0;
}
