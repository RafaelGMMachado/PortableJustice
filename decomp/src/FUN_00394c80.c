extern char D_006EBE90[];
extern char D_003E3D90[];
extern char D_003FC188;
void FUN_003887b0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00394c80(void)
{
    if (*(int *)D_006EBE90 == 0) {
        FUN_003887b0();
        FUN_00345c10(D_006EBE90, D_003E3D90, &D_003FC188);
    }
    return D_006EBE90;
}
