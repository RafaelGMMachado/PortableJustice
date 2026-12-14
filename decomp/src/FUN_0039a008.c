extern char D_006EC580[];
extern char D_003E6498[];
extern char D_003FC188;
void FUN_003887b0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_0039a008(void)
{
    if (*(int *)D_006EC580 == 0) {
        FUN_003887b0();
        FUN_00345c10(D_006EC580, D_003E6498, &D_003FC188);
    }
    return D_006EC580;
}
