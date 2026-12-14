extern char D_006EC570[];
extern char D_003E6480[];
extern char D_003FC148;
void FUN_003883d0(void);
void FUN_00345c10(void *, char *, void *);

void *FUN_00399fb0(void)
{
    if (*(int *)D_006EC570 == 0) {
        FUN_003883d0();
        FUN_00345c10(D_006EC570, D_003E6480, &D_003FC148);
    }
    return D_006EC570;
}
