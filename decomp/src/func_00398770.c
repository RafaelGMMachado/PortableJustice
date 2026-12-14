extern char D_006EC400[];
extern char D_003E5D80[];
extern char D_003E5D98[];
void FUN_00398228(void);
void *FUN_003949c0(void);
void FUN_00345be8(void *, char *, char *, int);

void *func_00398770(void)
{
    if (*(int *)D_006EC400 == 0) {
        FUN_00398228();
        FUN_003949c0();
        FUN_00345be8(D_006EC400, D_003E5D80, D_003E5D98, 2);
    }
    return D_006EC400;
}
