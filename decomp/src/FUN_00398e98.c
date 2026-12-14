extern char D_006EC4D0[];
extern char D_003E5E40[];
extern char D_003E5D98[];
void FUN_00398228(void);
void *FUN_003949c0(void);
void FUN_00345be8(void *, char *, char *, int);

void *FUN_00398e98(void)
{
    if (*(int *)D_006EC4D0 == 0) {
        FUN_00398228();
        FUN_003949c0();
        FUN_00345be8(D_006EC4D0, D_003E5E40, D_003E5D98, 2);
    }
    return D_006EC4D0;
}
