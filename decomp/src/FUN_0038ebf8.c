extern char D_006EB490[];
extern char D_003DAB90[];
extern char D_003FC1B0;
void FUN_0038ac70(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0038ebf8(void)
{
    if (*(int *)D_006EB490 == 0) {
        FUN_0038ac70();
        FUN_00345c10(D_006EB490, D_003DAB90, &D_003FC1B0);
    }
    return D_006EB490;
}
