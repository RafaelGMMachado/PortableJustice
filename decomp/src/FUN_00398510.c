asm(".extern D_003FC240, 8");
extern char D_006EC388[];
extern char D_003E5CC8[];
extern char D_003FC240[8];
extern void FUN_003984d0(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00398510(void)
{
    if (*(int *)D_006EC388 == 0) {
        FUN_003984d0();
        FUN_00345c10(D_006EC388, D_003E5CC8, D_003FC240);
    }
    return D_006EC388;
}
