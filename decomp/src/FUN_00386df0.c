asm(".extern D_003FC138, 8");
extern char D_006EA3A0[];
extern char D_003D19A0[];
extern char D_003FC138[8];
extern void FUN_00386d90(void);
extern void FUN_00345c10(void *, char *, void *);

void *FUN_00386df0(void)
{
    if (*(int *)D_006EA3A0 == 0) {
        FUN_00386d90();
        FUN_00345c10(D_006EA3A0, D_003D19A0, D_003FC138);
    }
    return D_006EA3A0;
}
