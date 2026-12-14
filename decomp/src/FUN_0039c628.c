extern char D_006EC910[];
extern char D_003EA560[];
extern char D_003EA578[];
void FUN_0039c688(void);
void *FUN_003887f0(void);
void FUN_00345be8(void *, char *, char *, int);

void *FUN_0039c628(void)
{
    if (*(int *)D_006EC910 == 0) {
        FUN_0039c688();
        FUN_003887f0();
        FUN_00345be8(D_006EC910, D_003EA560, D_003EA578, 2);
    }
    return D_006EC910;
}
